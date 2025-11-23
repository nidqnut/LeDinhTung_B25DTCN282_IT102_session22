#include<stdio.h>
#include<string.h>
typedef struct{
    char name[50];
    int age;
    float grade;
}Student;
void inputStu(Student student[],int *n){
    printf("Nhap so luong hoc sinh: ");
    scanf("%d",n);
    getchar();
    for(int i=0;i<*n;i++){
        printf("Nhap thong tin hoc sinh thu %d",i+1);
        fflush(stdin);
        printf("\nNhap ten hoc sinh: ");
        fgets(student[i].name,sizeof(student[i].name),stdin);
        student[i].name[strcspn(student[i].name,"\n")]='\0';
        printf("\nNhap tuoi hoc sinh: ");
        scanf("%d",&student[i].age);
        getchar();
        printf("\nNhap diem trung bình cua hoc sinh: ");
        scanf("%f",&student[i].grade);
        getchar();
    }
}
void printStu(Student student[],int n){
    printf("=====Bang hoc sinh=====");
    for(int i=0;i<n;i++){
        printf("Ten: %s | Tuoi: %d | Diem trung binh: %.2f\n",
                student[i].name, student[i].age, student[i].grade);
    }
}
void caculateAvg(Student student[],int n){
    if(n==0){
        printf("Khong co hoc sinh vui long nhap thong tin hoc sinh\n");
    }else{
        float sum=0;
        for(int i=0;i<n;i++){
            sum+=student[i].grade;
        }
        printf("Diem trung binh cua hoc sinh la: %.2f\n",sum / n);
    }
}
int main(){
    int n;
    Student student[100];
    int choice;
    do{
        printf("===MENU===");
        printf("\n1.Nhap thong tin hoc sinh");
        printf("\n2.Hien thi thong tin hoc sinh");
        printf("\n3.Tinh diem trung binh");
        printf("\n0.Thoat chuong trinh");
        printf("\nLua chon cua ban la: ");
        scanf("%d",&choice);
        switch(choice){
            case 1:
            inputStu(student,&n);
            break;
            case 2:
            if(n==0){
                printf("Mang rong vui long nhap lai");
            }
            printStu(student,n);
            break;
            case 3:
            if(n==0){
                printf("Mang rong vui long nhap lại");
            }
            caculateAvg(student,n);
            break;
            default:
            printf("Khong hop le vui long nhap lai");
        }
    }
    while(choice!=0);
    return 0;
}