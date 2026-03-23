#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Sai cu phap");
        return 1;
    }

    int port = atoi(argv[1]);
    const char *greeting_file = argv[2];
    const char *output_file = argv[3];

    //Doc cau chao tu tep tin
    FILE *f_greet = fopen(greeting_file, "r");
    char greeting[1024] = {0};
    if (f_greet != NULL) {
        fread(greeting, 1, sizeof(greeting) - 1, f_greet);
        fclose(f_greet);
    } else {
        strcpy(greeting, "Hello from server (File chao khong ton tai!)\n");
    }

    int listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    int opt = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if (bind(listener, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    if (listen(listener, 5) < 0) {
        perror("listen() failed");
        exit(1);
    }

    printf("Server dang lang nghe o cong %d...\n", port);

    struct sockaddr_in client_addr;
    int client_addr_len = sizeof(client_addr);
    
    while (1) {
        int client = accept(listener, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client < 0) continue;

        printf("Client moi ket noi: IP %s, Port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        //Gui loi chao toi Client
        send(client, greeting, strlen(greeting), 0);

        //Mo tep de ghi noi dung Client gui
        FILE *f_out = fopen(output_file, "a");
        if (f_out == NULL) {
            perror("Khong the mo tep luu noi dung");
            close(client);
            continue;
        }

        char buf[1024];
        while (1) {
            int n = recv(client, buf, sizeof(buf), 0);
            if (n <= 0) {
                printf("Disconnected\n");
                break;
            }
            buf[n] = 0; 
            printf("Client send: %s", buf);
            // Ghi vao file
            fprintf(f_out, "%s", buf);
            fflush(f_out);
        }

        fclose(f_out);
        close(client);
    }

    close(listener);
    return 0;
}