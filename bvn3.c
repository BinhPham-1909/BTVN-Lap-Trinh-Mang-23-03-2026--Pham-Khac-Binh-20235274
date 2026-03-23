#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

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

    int client = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(argv[1]);
    addr.sin_port = htons(atoi(argv[2]));

    if (connect(client, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect() failed");
        return 1;
    }
    printf("Sever Connected\n");

    SinhVien sv;
    
    printf("NHAP THONG TIN SINH VIEN\n");
    
    printf("MSSV: ");
    fgets(sv.mssv, sizeof(sv.mssv), stdin);
    sv.mssv[strcspn(sv.mssv, "\n")] = 0;

    printf("Ho ten: ");
    fgets(sv.ho_ten, sizeof(sv.ho_ten), stdin);
    sv.ho_ten[strcspn(sv.ho_ten, "\n")] = 0;

    printf("Ngay sinh (YYYY-MM-DD): ");
    fgets(sv.ngay_sinh, sizeof(sv.ngay_sinh), stdin);
    sv.ngay_sinh[strcspn(sv.ngay_sinh, "\n")] = 0;

    printf("Diem GPA: ");
    scanf("%f", &sv.gpa);

    // Gui struct SinhVien qua mang 
    int bytes_sent = send(client, &sv, sizeof(SinhVien), 0);
    if (bytes_sent == sizeof(SinhVien)) {
        printf("\n=> Da gui du lieu thanh cong!\n");
    } else {
        printf("\n=> Loi gui du lieu!\n");
    }

    close(client);
    return 0;
}