#include <stdio.h>
#include <string.h>

#define MAX 100

char hoLot[MAX][50];
char ten[MAX][30];
char ngaySinh[MAX][15];
char gioiTinh[MAX][10];
char diaChi[MAX][100];
char maSV[MAX][20];
char emailSV[MAX][50];

int soLuong = 0;
int daSapXep = 0;
int daCapMa = 0;
char tenFile[100];

/* ===================== HAM HO TRO NHAP CHUOI ===================== */
void xoaKyTuXuongDong(char s[]) {
    int len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

void nhapChuoi(char s[], int size) {
    fgets(s, size, stdin);
    xoaKyTuXuongDong(s);
}

void xoaBoDem() {
    while (getchar() != '\n');
}

/* ===================== HAM DOI CHU THUONG ===================== */
void doiThanhChuThuong(char s[]) {
    int i;
    for (i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
}

/* ===================== HAM HOAN DOI TOAN BO THONG TIN SINH VIEN ===================== */
void hoanDoiSinhVien(int i, int j) {
    char temp[100];

    strcpy(temp, hoLot[i]);
    strcpy(hoLot[i], hoLot[j]);
    strcpy(hoLot[j], temp);

    strcpy(temp, ten[i]);
    strcpy(ten[i], ten[j]);
    strcpy(ten[j], temp);

    strcpy(temp, ngaySinh[i]);
    strcpy(ngaySinh[i], ngaySinh[j]);
    strcpy(ngaySinh[j], temp);

    strcpy(temp, gioiTinh[i]);
    strcpy(gioiTinh[i], gioiTinh[j]);
    strcpy(gioiTinh[j], temp);

    strcpy(temp, diaChi[i]);
    strcpy(diaChi[i], diaChi[j]);
    strcpy(diaChi[j], temp);

    strcpy(temp, maSV[i]);
    strcpy(maSV[i], maSV[j]);
    strcpy(maSV[j], temp);

    strcpy(temp, emailSV[i]);
    strcpy(emailSV[i], emailSV[j]);
    strcpy(emailSV[j], temp);
}

/* ===================== HAM LUU FILE ===================== */
void luuFile() {
    FILE *f = fopen(tenFile, "w");
    int i;

    if (f == NULL) {
        printf("Khong mo duoc file de ghi!\n");
        return;
    }

    fprintf(f, "%d\n", soLuong);
    fprintf(f, "%d\n", daSapXep);
    fprintf(f, "%d\n", daCapMa);

    for (i = 0; i < soLuong; i++) {
        fprintf(f, "%s\n", hoLot[i]);
        fprintf(f, "%s\n", ten[i]);
        fprintf(f, "%s\n", ngaySinh[i]);
        fprintf(f, "%s\n", gioiTinh[i]);
        fprintf(f, "%s\n", diaChi[i]);
        fprintf(f, "%s\n", maSV[i]);
        fprintf(f, "%s\n", emailSV[i]);
    }

    fclose(f);
}

/* ===================== HAM DOC FILE ===================== */
void docFile() {
    FILE *f = fopen(tenFile, "r");
    int i;

    if (f == NULL) {
        printf("Chua co file lop, se tao moi.\n");
        return;
    }

    fscanf(f, "%d\n", &soLuong);
    fscanf(f, "%d\n", &daSapXep);
    fscanf(f, "%d\n", &daCapMa);

    for (i = 0; i < soLuong; i++) {
        fgets(hoLot[i], sizeof(hoLot[i]), f); xoaKyTuXuongDong(hoLot[i]);
        fgets(ten[i], sizeof(ten[i]), f); xoaKyTuXuongDong(ten[i]);
        fgets(ngaySinh[i], sizeof(ngaySinh[i]), f); xoaKyTuXuongDong(ngaySinh[i]);
        fgets(gioiTinh[i], sizeof(gioiTinh[i]), f); xoaKyTuXuongDong(gioiTinh[i]);
        fgets(diaChi[i], sizeof(diaChi[i]), f); xoaKyTuXuongDong(diaChi[i]);
        fgets(maSV[i], sizeof(maSV[i]), f); xoaKyTuXuongDong(maSV[i]);
        fgets(emailSV[i], sizeof(emailSV[i]), f); xoaKyTuXuongDong(emailSV[i]);
    }

    fclose(f);
    printf("Da doc du lieu tu file thanh cong!\n");
}

/* ===================== THEM SINH VIEN ===================== */
void themSinhVien() {
    if (soLuong >= MAX) {
        printf("Danh sach da day!\n");
        return;
    }

    printf("Nhap ho lot: ");
    nhapChuoi(hoLot[soLuong], sizeof(hoLot[soLuong]));

    printf("Nhap ten: ");
    nhapChuoi(ten[soLuong], sizeof(ten[soLuong]));

    printf("Nhap ngay sinh (dd/mm/yyyy): ");
    nhapChuoi(ngaySinh[soLuong], sizeof(ngaySinh[soLuong]));

    printf("Nhap gioi tinh: ");
    nhapChuoi(gioiTinh[soLuong], sizeof(gioiTinh[soLuong]));

    printf("Nhap dia chi: ");
    nhapChuoi(diaChi[soLuong], sizeof(diaChi[soLuong]));

    strcpy(maSV[soLuong], "");
    strcpy(emailSV[soLuong], "");

    soLuong++;
    daSapXep = 0;
    daCapMa = 0;

    luuFile();
    printf("Them sinh vien thanh cong!\n");
}

/* ===================== SAP XEP DANH SACH ===================== */
void sapXepDanhSach() {
    int i, j;
    for (i = 0; i < soLuong - 1; i++) {
        for (j = i + 1; j < soLuong; j++) {
            if (strcmp(ten[i], ten[j]) > 0) {
                hoanDoiSinhVien(i, j);
            } else if (strcmp(ten[i], ten[j]) == 0) {
                if (strcmp(hoLot[i], hoLot[j]) > 0) {
                    hoanDoiSinhVien(i, j);
                }
            }
        }
    }

    daSapXep = 1;
    daCapMa = 0; /* sap xep lai thi ma SV cu co the khong con dung thu tu */
    luuFile();
    printf("Da sap xep danh sach theo Ten va Ho lot!\n");
}

/* ===================== XOA SINH VIEN ===================== */
void xoaSinhVien() {
    char maCanXoa[20];
    int i, j, timThay = 0;

    if (soLuong == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("Nhap ma sinh vien can xoa: ");
    nhapChuoi(maCanXoa, sizeof(maCanXoa));

    for (i = 0; i < soLuong; i++) {
        if (strcmp(maSV[i], maCanXoa) == 0) {
            timThay = 1;
            for (j = i; j < soLuong - 1; j++) {
                strcpy(hoLot[j], hoLot[j + 1]);
                strcpy(ten[j], ten[j + 1]);
                strcpy(ngaySinh[j], ngaySinh[j + 1]);
                strcpy(gioiTinh[j], gioiTinh[j + 1]);
                strcpy(diaChi[j], diaChi[j + 1]);
                strcpy(maSV[j], maSV[j + 1]);
                strcpy(emailSV[j], emailSV[j + 1]);
            }
            soLuong--;
            luuFile();
            printf("Xoa sinh vien thanh cong!\n");
            break;
        }
    }

    if (!timThay) {
        printf("Khong tim thay sinh vien co ma %s\n", maCanXoa);
    }
}

/* ===================== TIM SINH VIEN ===================== */
void timSinhVien() {
    int chon, i, timThay = 0;
    char tuKhoa[50];

    if (soLuong == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("1. Tim theo ma sinh vien\n");
    printf("2. Tim theo ten\n");
    printf("Chon: ");
    scanf("%d", &chon);
    xoaBoDem();

    if (chon == 1) {
        printf("Nhap ma sinh vien: ");
        nhapChuoi(tuKhoa, sizeof(tuKhoa));

        for (i = 0; i < soLuong; i++) {
            if (strcmp(maSV[i], tuKhoa) == 0) {
                timThay = 1;
                printf("\n--- THONG TIN SINH VIEN ---\n");
                printf("Ho lot: %s\n", hoLot[i]);
                printf("Ten: %s\n", ten[i]);
                printf("Ngay sinh: %s\n", ngaySinh[i]);
                printf("Gioi tinh: %s\n", gioiTinh[i]);
                printf("Dia chi: %s\n", diaChi[i]);
                printf("Ma SV: %s\n", maSV[i]);
                printf("Email: %s\n", emailSV[i]);
            }
        }
    } else if (chon == 2) {
        printf("Nhap ten: ");
        nhapChuoi(tuKhoa, sizeof(tuKhoa));

        for (i = 0; i < soLuong; i++) {
            if (strcmp(ten[i], tuKhoa) == 0) {
                timThay = 1;
                printf("\n--- THONG TIN SINH VIEN ---\n");
                printf("Ho lot: %s\n", hoLot[i]);
                printf("Ten: %s\n", ten[i]);
                printf("Ngay sinh: %s\n", ngaySinh[i]);
                printf("Gioi tinh: %s\n", gioiTinh[i]);
                printf("Dia chi: %s\n", diaChi[i]);
                printf("Ma SV: %s\n", maSV[i]);
                printf("Email: %s\n", emailSV[i]);
            }
        }
    } else {
        printf("Lua chon khong hop le!\n");
        return;
    }

    if (!timThay) {
        printf("Khong tim thay sinh vien!\n");
    }
}

/* ===================== CAP MA SINH VIEN ===================== */
void capMaSinhVien() {
    int i;

    if (soLuong == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    if (!daSapXep) {
        printf("Loi: Phai sap xep danh sach truoc khi cap ma sinh vien!\n");
        return;
    }

    for (i = 0; i < soLuong; i++) {
        sprintf(maSV[i], "SV%03d", i + 1);
    }

    daCapMa = 1;
    luuFile();
    printf("Da cap ma sinh vien thanh cong!\n");
}

/* ===================== CAP EMAIL ===================== */
void capEmail() {
    int i;
    char temp[50];

    if (soLuong == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    if (!daCapMa) {
        printf("Loi: Phai cap ma sinh vien truoc khi cap email!\n");
        return;
    }

    for (i = 0; i < soLuong; i++) {
        strcpy(temp, maSV[i]);
        doiThanhChuThuong(temp);
        strcpy(emailSV[i], temp);
        strcat(emailSV[i], "@sv.edu.vn");
    }

    luuFile();
    printf("Da cap email cho sinh vien thanh cong!\n");
}

/* ===================== IN DANH SACH ===================== */
void inDanhSach() {
    int i;

    if (soLuong == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n================ DANH SACH SINH VIEN ================\n");
    printf("%-5s %-20s %-10s %-15s %-10s %-20s %-10s %-25s\n",
           "STT", "Ho lot", "Ten", "Ngay sinh", "Gioi tinh", "Dia chi", "Ma SV", "Email");

    for (i = 0; i < soLuong; i++) {
        printf("%-5d %-20s %-10s %-15s %-10s %-20s %-10s %-25s\n",
               i + 1, hoLot[i], ten[i], ngaySinh[i], gioiTinh[i], diaChi[i], maSV[i], emailSV[i]);
    }
}

/* ===================== MENU ===================== */
void menu() {
    printf("\n========== QUAN LY DANH SACH SINH VIEN ==========\n");
    printf("1. Them sinh vien\n");
    printf("2. Sap xep danh sach\n");
    printf("3. Xoa sinh vien\n");
    printf("4. Tim sinh vien\n");
    printf("5. Cap ma sinh vien\n");
    printf("6. Cap email\n");
    printf("7. In ra danh sach\n");
    printf("8. Thoat\n");
    printf("Chon chuc nang: ");
}

/* ===================== MAIN ===================== */
int main() {
    int chon;

    printf("Nhap ten file lop (vi du lop1.txt): ");
    nhapChuoi(tenFile, sizeof(tenFile));

    docFile();

    do {
        menu();
        scanf("%d", &chon);
        xoaBoDem();

        switch (chon) {
            case 1:
                themSinhVien();
                break;
            case 2:
                sapXepDanhSach();
                break;
            case 3:
                xoaSinhVien();
                break;
            case 4:
                timSinhVien();
                break;
            case 5:
                capMaSinhVien();
                break;
            case 6:
                capEmail();
                break;
            case 7:
                inDanhSach();
                break;
            case 8:
                luuFile();
                printf("Da luu file. Thoat chuong trinh!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (chon != 8);

    return 0;
}
