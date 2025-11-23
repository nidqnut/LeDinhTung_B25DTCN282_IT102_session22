#include<stdio.h>
#include<string.h>
typedef struct {
    char name[50];
    char phoneNumber[15];
    char email[50];
}Contact;
void inputContact(Contact contacts[],int *n){
    printf("Nhap so luong lien lac: ");
    scanf("%d",n);
    getchar();
    for(int i=0;i<*n;i++){
        printf("Nhap lien lac thu %d",i+1);
        fflush(stdin);
        printf("\nNhap ten lien lac: ");
        fgets(contacts[i].name,sizeof(contacts[i].name),stdin);
        contacts[i].name[strcspn(contacts[i].name,"\n")]='\0';
        printf("\nNhap so dien thoai: " );
        fgets(contacts[i].phoneNumber,sizeof(contacts[i].phoneNumber),stdin);
        contacts[i].phoneNumber[strcspn(contacts[i].phoneNumber,"\n")]='\0';
        printf("\nNhap email: ");
        fgets(contacts[i].email,sizeof(contacts[i].email),stdin);
        contacts[i].email[strcspn(contacts[i].email,"\n")]='\0';
    }
}
void printContact(Contact contacs[],int n){
    printf("\n===Bang lien lac===\n");
    for(int i=0;i<n;i++){
        printf("\nSo lien lac thu %d"
               "\nTen: %s"
               "\nSo dien thoai: %s"
               "\nEmail: %s\n",i+1,contacs[i].name,contacs[i].phoneNumber,contacs[i].email);
    }
}
void searchName(Contact contacts[],int n,char key[]){
    int found=0;
    for(int i=0;i<n;i++){
        if(strcmp(contacts[i].name,key)==0){
            printf("\n===Tim thay hoc sinh nay===\n");
            printf("\nTen:%s",contacts[i].name);
            printf("\nSo dien thoai: %s",contacts[i].phoneNumber);
            printf("\nEmail: %s",contacts[i].email);
            return;
        }
    }
    if(!found){
        printf("\nKhong tim thay so lien lac\n");
    }
}
void delName(Contact contacts[],int *n,char key[]){
    for(int i=0;i<*n;i++){
        if(strcmp(contacts[i].name,key)==0){
            for(int j=i;j<*n-1;j++){
                contacts[j]=contacts[j+1];
            }
            (*n)--;
            printf("\nDa xoa thanh cong\n");
            return;
        }
    }
    printf("\nKhong tim thay so lien lac\n");
}
int main(){
    Contact contacts[100];
    int choice;
    int n=0;
    do{
        printf("====Menu====");
        printf("\n1.Them lien he moi");
        printf("\n2.Hien thi lien he");
        printf("\n3.Tim kiem theo ten");
        printf("\n4.Xoa lien he theo ten");
        printf("\n5.Thoat chuong trinh");
        printf("\nLua chon cua ban la: ");
        scanf("%d",&choice);
        getchar();
        switch (choice){
        case 1:
           inputContact(contacts,&n);
            break;
        case 2:
        if(n==0){
            printf("Loi vui long nhap lai");
        }else{
           printContact(contacts,n);
        }   
           break;
        case 3:{
           char key[100];
           printf("Nhap ten lien lac can tim: ");
           fgets(key,sizeof(key),stdin);
           key[strcspn(key,"\n")]='\0';
           searchName(contacts,n,key);
           break;
        }
        case 4:{
           char key[50];
           printf("Nhap ten lien lac can xoa: ");
           fgets(key,sizeof(key),stdin);
           key[strcspn(key,"\n")]='\0';
           delName(contacts,&n,key);
           break;
        }
        case 5:
           printf("Thoat chuong trinh");
           break;
        default:
           printf("Lua chon khong hop le");
            break;
        }
    }while(choice!=5);
    return 0;
}