#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "network.h"
#include "game.h"

#define PORT 5000
static int fd;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t ready = PTHREAD_COND_INITIALIZER;
static int pending, closed, move[4];

/* Receiver owns socket reads; the game thread consumes its mailbox. */
static void *receiveMoves(void *unused) {
    (void)unused;
    FILE *in = fdopen(dup(fd), "r");
    char line[128], extra;
    int m[4];
    while (in && fgets(line, sizeof line, in)) {
        if (sscanf(line, "%d %d %d %d %c", &m[0], &m[1], &m[2], &m[3], &extra) != 4) break;
        pthread_mutex_lock(&lock);
        while (pending && !closed) pthread_cond_wait(&ready, &lock);
        if (closed) { pthread_mutex_unlock(&lock); break; }
        memcpy(move, m, sizeof move);
        pending = 1;
        pthread_cond_broadcast(&ready);
        pthread_mutex_unlock(&lock);
    }
    if (in) fclose(in);
    pthread_mutex_lock(&lock);
    closed = 1;
    pthread_cond_broadcast(&ready);
    pthread_mutex_unlock(&lock);
    return NULL;
}
int networkReceive(int *a, int *b, int *c, int *d) {
    pthread_mutex_lock(&lock);
    while (!pending && !closed) pthread_cond_wait(&ready, &lock);
    int ok = pending;
    if (ok) { *a=move[0]; *b=move[1]; *c=move[2]; *d=move[3]; pending=0; pthread_cond_broadcast(&ready); }
    pthread_mutex_unlock(&lock);
    return ok;
}
int networkSend(int a,int b,int c,int d) {
    char line[128];
    int n=snprintf(line,sizeof line,"%d %d %d %d\n",a,b,c,d);
    for(int i=0;i<n;) { ssize_t k=send(fd,line+i,(size_t)(n-i),0); if(k<=0)return 0; i+=(int)k; }
    return 1;
}
int networkGame(int host) {
    struct sockaddr_in addr = {0};
    addr.sin_family=AF_INET; addr.sin_port=htons(PORT);
    int s=socket(AF_INET,SOCK_STREAM,0);
    if(s<0){perror("socket");return 1;}
    if(host){
        int yes=1; setsockopt(s,SOL_SOCKET,SO_REUSEADDR,&yes,sizeof yes);
        addr.sin_addr.s_addr=htonl(INADDR_ANY);
        if(bind(s,(struct sockaddr*)&addr,sizeof addr)<0 || listen(s,1)<0){perror("host");close(s);return 1;}
        printf("Waiting for Player B on port %d...\n",PORT); fflush(stdout);
        fd=accept(s,NULL,NULL); close(s);
        if(fd<0){perror("accept");return 1;}
    }else{
        char ip[64]; printf("Host IPv4 address: "); fflush(stdout);
        if(!fgets(ip,sizeof ip,stdin)){close(s);return 1;}
        ip[strcspn(ip,"\r\n")]=0;
        if(inet_pton(AF_INET,ip,&addr.sin_addr)!=1){puts("Invalid IPv4 address");close(s);return 1;}
        if(connect(s,(struct sockaddr*)&addr,sizeof addr)<0){perror("connect");close(s);return 1;} fd=s;
    }
    signal(SIGPIPE,SIG_IGN);
    pthread_t thread;
    if(pthread_create(&thread,NULL,receiveMoves,NULL)!=0){close(fd);return 1;}
    printf("Connected. You are Player %c.\n",host?'A':'B');
    playGame(host?3:4);
    pthread_mutex_lock(&lock); closed=1; pthread_cond_broadcast(&ready); pthread_mutex_unlock(&lock);
    shutdown(fd,SHUT_RDWR); pthread_join(thread,NULL); close(fd);
    return 0;
}
