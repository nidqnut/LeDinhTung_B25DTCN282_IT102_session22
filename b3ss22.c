#include <stdio.h>
#include <string.h>

typedef struct {
    int ngay, thang, nam;
} NgaySinh;

typedef struct {
    char maSV[20];
    char hoTen[50];
    NgaySinh ngaySinh;
    char diaChi[100];
    char dienThoai[20];
} SinhVien;

void nhap1SV(SinhVien *sv) {
    getchar(); 
    printf("Nhap ma sinh vien: ");
    fgets(sv->maSV, sizeof(sv->maSV), stdin); sv->maSV[strcspn(sv->maSV, "\n")] = '\0';

    printf("Nhap ho va ten: ");
    fgets(sv->hoTen, sizeof(sv->hoTen), stdin); sv->hoTen[strcspn(sv->hoTen, "\n")] = '\0';

    printf("Nhap ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &sv->ngaySinh.ngay, &sv->ngaySinh.thang, &sv->ngaySinh.nam);
    getchar();

    printf("Nhap dia chi: ");
    fgets(sv->diaChi, sizeof(sv->diaChi), stdin); sv->diaChi[strcspn(sv->diaChi, "\n")] = '\0';

    printf("Nhap dien thoai: ");
    fgets(sv->dienThoai, sizeof(sv->dienThoai), stdin); sv->dienThoai[strcspn(sv->dienThoai, "\n")] = '\0';
}

void hien1SV(SinhVien sv) {
    printf("\nMa SV: %s\n", sv.maSV);
    printf("Ho ten: %s\n", sv.hoTen);
    printf("Ngay sinh: %02d/%02d/%04d\n", sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam);
    printf("Dia chi: %s\n", sv.diaChi);
    printf("Dien thoai: %s\n", sv.dienThoai);
}

void nhapDanhSach(SinhVien ds[], int *n) {
    printf("Nhap so luong sinh vien: ");
    scanf("%d", n);
    for (int i = 0; i < *n; i++) {
        printf("\n--- Nhap sinh vien thu %d ---\n", i + 1);
        nhap1SV(&ds[i]);
    }
}

void hienDanhSach(SinhVien ds[], int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("\n=== Sinh vien %d ===\n", i + 1);
        hien1SV(ds[i]);
    }
}

void themCuoi(SinhVien ds[], int *n) {
    printf("\n--- Them sinh vien vao cuoi ---\n");
    nhap1SV(&ds[*n]);
    (*n)++;
}

int timTheoMa(SinhVien ds[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0)
            return i;
    }
    return -1;
}

void xoaTheoMa(SinhVien ds[], int *n) {
    char ma[20];
    getchar();
    printf("Nhap ma sinh vien can xoa: ");
    fgets(ma, sizeof(ma), stdin); ma[strcspn(ma, "\n")] = '\0';

    int pos = timTheoMa(ds, *n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++)
        ds[i] = ds[i + 1];

    (*n)--;
    printf("Da xoa thanh cong!\n");
}

void capNhatTheoMa(SinhVien ds[], int n) {
    char ma[20];
    getchar();
    printf("Nhap ma sinh vien can cap nhat: ");
    fgets(ma, sizeof(ma), stdin); ma[strcspn(ma, "\n")] = '\0';

    int pos = timTheoMa(ds, n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    printf("\n--- Cap nhat thong tin ---\n");
    nhap1SV(&ds[pos]);
    printf("Cap nhat thanh cong!\n");
}

void sapXepTheoTen(SinhVien ds[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0) {
                SinhVien tmp = ds[i];
                ds[i] = ds[j];
                ds[j] = tmp;
            }
        }
    }
    printf("Da sap xep xong!\n");
}

int main() {
    SinhVien ds[100];
    int n = 0, choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap thong tin sinh vien\n");
        printf("2. Hien thi danh sach sinh vien\n");
        printf("3. Them sinh vien vao cuoi danh sach\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat sinh vien theo ma\n");
        printf("6. Sap xep theo ho ten (A-Z)\n");
        printf("7. Tim sinh vien theo ma\n");
        printf("0. Thoat\n");
        printf("Lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: nhapDanhSach(ds, &n); break;
            case 2: hienDanhSach(ds, n); break;
            case 3: themCuoi(ds, &n); break;
            case 4: xoaTheoMa(ds, &n); break;
            case 5: capNhatTheoMa(ds, n); break;
            case 6: sapXepTheoTen(ds, n); break;
            case 7: {
                char ma[20];
                getchar();
                printf("Nhap ma SV can tim: ");
                fgets(ma, sizeof(ma), stdin);
                ma[strcspn(ma, "\n")] = '\0';
                int pos = timTheoMa(ds, n, ma);
                if (pos == -1) printf("Khong tim thay!\n");
                else hien1SV(ds[pos]);
                break;
            }
            case 0: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon sai!\n");
        }
    } while (choice != 0);

    return 0;
}