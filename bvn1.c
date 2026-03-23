#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<arpa/inet.h>
#include<string.h>
#include<unistd.h>
int main(int argc, char *argv[]){
    if(argc!=3){
        printf("Sai cu phap");
        return 1;
    }
    int client=socket(AF_INET, SOCK_STREAM,IPPROTO_TCP);
    if(client<0){
        perror("socket() failed");
        return 1;
    }
    struct sockaddr_in addr;
    addr.sin_family=AF_INET;
    addr.sin_addr.s_addr=inet_addr(argv[1]);
    addr.sin_port=htons(atoi(argv[2]));
    int ret=connect(client,(struct sockaddr *)&addr,sizeof(addr));
    if(ret<0){
    perror("connect() failed");
    return 1;
    }
    printf("Connected\n");
    char greeting_buf[1024];
    int bytes_received = recv(client, greeting_buf, sizeof(greeting_buf) - 1, 0);
    if (bytes_received > 0) {
        greeting_buf[bytes_received] = 0;
        printf("Server send: %s\n", greeting_buf);
    }
    char buf[2048];
    printf("Enter String:");
    while(fgets(buf,sizeof(buf),stdin)!=NULL){
        send(client,buf,strlen(buf),0);
    }
    close(client);
    return 0;
    
}