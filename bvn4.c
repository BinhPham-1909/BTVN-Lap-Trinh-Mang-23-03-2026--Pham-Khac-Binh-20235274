#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

typedef struct {
    char mssv[20];
    char ho_ten[50];
    char ngay_sinh[20];
    float gpa;
} SinhVien;

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Sai cu phap");
        return 1;
    }

    int port = atoi(argv[1]);
    const char *log_file = argv[2];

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

    printf("Server Sinh Vien dang chay tren cong %d...\n", port);

    struct sockaddr_in client_addr;
    int client_addr_len = sizeof(client_addr);

    while (1) {
        int client = accept(listener, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client < 0) continue;

        //Lay IP cua Client
        char *client_ip = inet_ntoa(client_addr.sin_addr);

        //Lay thoi gian hien tai cua he thong
        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);
        char time_str[30];
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info); 

        //Nhan struct SinhVien tu Client
        SinhVien sv;
        int n = recv(client, &sv, sizeof(SinhVien), 0);
        
        if (n == sizeof(SinhVien)) {
            //Mo file log de ghi them vao
            FILE *f_log = fopen(log_file, "a");
            if (f_log != NULL) {
                // Ghi vao file theo dung dinh dang
                fprintf(f_log, "%s %s %s %s %s %.2f\n", 
                        client_ip, time_str, sv.mssv, sv.ho_ten, sv.ngay_sinh, sv.gpa);
                fclose(f_log);
                
                // In ra man hinh
                printf("Da nhan va ghi log: %s | %s | %s\n", client_ip, sv.mssv, sv.ho_ten);
            } else {
                perror("Khong the mo file log");
            }
        }

        close(client);
    }

    close(listener);
    return 0;
}