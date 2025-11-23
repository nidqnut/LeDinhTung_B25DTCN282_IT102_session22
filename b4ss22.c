#include <stdio.h>
#include <string.h>

#define MAX_ORDERS 1000  
struct Date {
    int day, month, year;
};
struct Order {
    char orderId[50];      
    char customerName[100]; 
    struct Date orderDate; 
    double totalAmount;    
    char status[20];        
};
struct OrderManager {
    struct Order orders[MAX_ORDERS]; 
    int size;                        
};
void initOrderManager(struct OrderManager* om) {
    om->size = 0;
}
void addOrder(struct OrderManager* om) {
    if (om->size == MAX_ORDERS) {
        printf("Danh sach da day, khong the them.\n");
        return;
    }
    printf("Nhap ma don hang: ");
    fgets(om->orders[om->size].orderId, sizeof(om->orders[om->size].orderId), stdin);
    om->orders[om->size].orderId[strcspn(om->orders[om->size].orderId, "\n")] = '\0';
    printf("Nhap ten khach hang: ");
    fgets(om->orders[om->size].customerName, sizeof(om->orders[om->size].customerName), stdin);
    om->orders[om->size].customerName[strcspn(om->orders[om->size].customerName, "\n")] = '\0';
    printf("Nhap ngay dat hang (dd mm yyyy): ");
    scanf("%d %d %d", &om->orders[om->size].orderDate.day, &om->orders[om->size].orderDate.month, &om->orders[om->size].orderDate.year);
    printf("Nhap tong tien: ");
    scanf("%lf", &om->orders[om->size].totalAmount);
    printf("Nhap trang thai (Dang xu ly, Da giao, Huy): ");
    getchar();
    fgets(om->orders[om->size].status, sizeof(om->orders[om->size].status), stdin);
    om->orders[om->size].status[strcspn(om->orders[om->size].status, "\n")] = '\0';
    om->size++;
    printf("Da them don hang.\n");
}
void displayAll(struct OrderManager* om) {
    if (om->size == 0) {
        printf("Danh sach trong.\n");
        return;
    }
    for (int i = 0; i < om->size; ++i) {
        printf("Ma: %s, Ten KH: %s, Ngay: %d/%d/%d, Tong tien: %.2f, Trang thai: %s\n",
               om->orders[i].orderId, om->orders[i].customerName,
               om->orders[i].orderDate.day, om->orders[i].orderDate.month, om->orders[i].orderDate.year,
               om->orders[i].totalAmount, om->orders[i].status);
    }
}
int findIndexById(struct OrderManager* om, const char* id) {
    for (int i = 0; i < om->size; ++i) {
        if (strcmp(om->orders[i].orderId, id) == 0) {
            return i;
        }
    }
    return -1;
}
void updateStatus(struct OrderManager* om) {
    char id[50];
    printf("Nhap ma don hang can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    int index = findIndexById(om, id);
    if (index == -1) {
        printf("Khong tim thay don hang.\n");
        return;
    }
    printf("Nhap trang thai moi (Dang xu ly, Da giao, Huy): ");
    fgets(om->orders[index].status, sizeof(om->orders[index].status), stdin);
    om->orders[index].status[strcspn(om->orders[index].status, "\n")] = '\0';
    printf("Da cap nhat.\n");
}
void deleteOrder(struct OrderManager* om) {
    char id[50];
    printf("Nhap ma don hang can xoa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    int index = findIndexById(om, id);
    if (index == -1) {
        printf("Khong tim thay don hang.\n");
        return;
    }
    for (int i = index; i < om->size - 1; ++i) {
        om->orders[i] = om->orders[i + 1];
    }
    om->size--;
    printf("Da xoa.\n");
}
void sortByTotalAmount(struct OrderManager* om, int order) {
    for (int i = 0; i < om->size - 1; ++i) {
        for (int j = i + 1; j < om->size; ++j) {
            int swapCondition = (order == 1) ? (om->orders[i].totalAmount > om->orders[j].totalAmount) : (om->orders[i].totalAmount < om->orders[j].totalAmount);
            if (swapCondition) {
                struct Order temp = om->orders[i];
                om->orders[i] = om->orders[j];
                om->orders[j] = temp;
            }
        }
    }
    printf("Da sap xep.\n");
}

void searchById(struct OrderManager* om) {
    char id[50];
    printf("Nhap ma don hang can tim: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    int index = findIndexById(om, id);
    if (index == -1) {
        printf("Khong tim thay don hang.\n");
        return;
    }
    printf("Thong tin don hang:\n");
    printf("Ma: %s, Ten KH: %s, Ngay: %d/%d/%d, Tong tien: %.2f, Trang thai: %s\n",
           om->orders[index].orderId, om->orders[index].customerName,
           om->orders[index].orderDate.day, om->orders[index].orderDate.month, om->orders[index].orderDate.year,
           om->orders[index].totalAmount, om->orders[index].status);
}

int main() {
    struct OrderManager om;
    initOrderManager(&om);
    int choice;
    do {
        printf("\nMenu:\n");
        printf("1. Nhap thong tin don hang\n");
        printf("2. Hien thi thong tin don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("7. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar(); 
        switch (choice) {
            case 1:
                addOrder(&om);
                break;
            case 2:
                displayAll(&om);
                break;
            case 3:
                updateStatus(&om);
                break;
            case 4:
                deleteOrder(&om);
                break;
            case 5: {
                int sortOrder;
                printf("Chon thu tu sap xep (1: Tang dan, 2: Giam dan): ");
                scanf("%d", &sortOrder);
                getchar();
                if (sortOrder == 1 || sortOrder == 2) {
                    sortByTotalAmount(&om, sortOrder);
                } else {
                    printf("Lua chon khong hop le.\n");
                }
                break;
            }
            case 6:
                searchById(&om);
                break;
            case 7:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le.\n");
        }
    } while (choice != 7);
    return 0;
}