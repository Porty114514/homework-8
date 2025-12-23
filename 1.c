#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define LEN sizeof(zuowei)
int zuowei[10][10];
void load(){
        int m = 0;
        FILE *fp = fopen("data.txt","r");
        if(fp == NULL){
                printf("首次运行，初始化座位数据\n");
                return;
        }
        for(int i=0;i<=9;i++){
                for(int j = 0;j<=9;j++){
                fscanf(fp,"%d",&zuowei[i][j]);
                }
        }
        fclose(fp);
        printf("数据加载成功\n");
}
void show(){
        printf("  ");
        for(int a = 1;a<=10;a++){
                printf("%d",a);
        }
        printf("\n");
        for(int i=0;i<=9;i++){
                printf("%d",i+1);
                if(i!=9){
                        printf(" ");
                }
                for(int j = 0;j<=9;j++){
                        if(zuowei[i][j] == 0){
                                printf("□");
                        }
                        if(zuowei[i][j] == 1){
                                printf("■");
                        }
                }
                printf("\n");
        }
}
void xuanpiao(){
        int hang,lie;
        int num = 0;
        char choose[2];
        while(1){
        printf("请输入你要选择的行数\n");
        scanf("%d",&hang);
        printf("请输入你要选择的列数\n");
        scanf("%d",&lie);
        if(hang<1||hang>10||lie<1||lie>10){
                printf("行列数都需要1-10\n");
        }
        if(zuowei[hang-1][lie-1] == 1){
                printf("不行，这里已经满员了\n");
        }
        if(zuowei[hang-1][lie-1] == 0){
                zuowei[hang-1][lie-1] = 1;
                printf("好的，购票成功\n");
                num++;
        }
        printf("你还要购票吗?(y/n)\n");
        scanf("%s",choose);
        if(strcmp(choose,"y") != 0){
                break;
        }
        }
        printf("请支付%d元\n",num * 114);
}
void save(){
        FILE *fp = fopen("data.txt","w");
        if(fp == NULL){
                printf("座位数据保存失败\n");
                return;
        }
        for(int i = 0;i<=9;i++){
                for(int j = 0;j<=9;j++){
                        fprintf(fp,"%d ",zuowei[i][j]);
                }
                fprintf(fp,"\n");
        }
        fclose(fp);
        printf("数据保存了\n");
}
int main(){
        for(int i=0;i<=9;i++){
                for(int j = 0;j<=9;j++){
                        zuowei[i][j] = 0;
                }
        }
        int n;
        load();
        system("clear");
        printf("查看座位请按1\n选座购票请按2\n退出系统请按3\n");
        scanf("%d",&n);
        switch(n){
                case 1:
                        show();
                        break;
                case 2:
                        show();
                        xuanpiao();
                        save();
                        break;
                case 3:
                        exit(0);
                        break;
        }
        return 0;
}
