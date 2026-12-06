/*
Programmer:Zaid
Section:BS-AI-1A
ROLL-NO;26k-0015
Program details:Pattern printing-- printing a pentagon on each input n, where n is the no of stars of each
side of pentagon. I break this question in two parts, first build the upper part and then lower one. I used
many loops and if else condition to solve this question by using my own logic.
*/
#include<stdio.h>
int main(){
    int n,nsp=6,nsp3=3;/*nsp-(no of spaces used in second part to make it hollow),nsp2-(no of spaces for first part
    and in first loop),nsp3-(no of spaces to make it hollow of first part)
    */
    printf("Enter the value of N:");
    scanf("%d",&n);
    int nsp2=n+(n-2);//nsp2 for any input n
    for (int l = 3; l <n; l++)
    {
        nsp+=4;//making the no of spaces in center of pentagon
        /* code */
    }
    //Upper part started
    for (int i = 1; i <n; i++)
    {
        for (int j = 1; j <=nsp2; j++)
        {
            printf(" ");
            /* code */
        }
        printf("*");
        if (i>1)
        {
            for (int k = 1; k <=nsp3; k++)
            {
                printf(" ");
                /* code */
            }
            printf("*");
            nsp3+=4;
            /* code */
        }
        printf("\n");
        nsp2-=2;
        
    }
    //lower Part started
    for (int i = 1; i<=n; i++)
    {
        for (int j= 1; j <i; j++)
        {
            printf(" ");
        }
        printf("*");
        if (i==n)
        {
            for (int m = 1; m <=n-2; m++)
            {
                printf(" *");
                /* code */
            }
        }else{
            for (int k = 1; k<=nsp; k++)
            {
                printf(" ");
            }

        }
        printf(" *");
        printf("\n");
        nsp-=2;
    }
}