/*
Programmer:Zaid
Section:BS-AI-1A
ROLL-NO;26k-0015
Program details:finding the first N taxicab numbers-- whhere we are using an interger n where it 
fix the value of and increment the value of b in the range of n that is after adding the cubes
of both we get n, if not so it increase the value of a and start checking with value of b,if yes,
then it count it and then in the same range means n if they find another numbers which are not
equavalent to a and b but after adding their cubes we get the same n, so then it ticks as found.
*/
#include<stdio.h>
//input using cmd line argument using *argv[](which is the the array of string pointers 
// and each pointer pointing each character of array its first character)
int main(int argc,char *argv[]){
    if (argc!=2)
    {
        return 0;
    }
    int N,c,d;
    //open file in reading mode
    FILE *fptr=fopen(argv[1],"r");
    fscanf(fptr,"%d",&N);
    fclose(fptr);

    int found=0, n,a,b;
    //no specific limit for n 
    for (n = 1;found<N;n++)
    {
        int count=0;
        for (a=1; a*a*a<n; a++)
        {
            for ( b=a; a*a*a+b*b*b<=n; b++)
            {
                if(a*a*a+b*b*b==n)
                {
                    if (count<1)
                    {
                        c=a;
                        d=b;
                        count++;
                    }else{
                        //(printing here because in if condition there are many 
                        // a and b can pass this condition but not 2nd)
                        printf("%d=",found+1);
                        printf("(%d^3+%d^3)=",a,b);
                        printf("(%d^3+%d^3)=",c,d);
                        count++;
                    }
                    
                }
            }
        }
        if (count>=2)
        {
            printf("%d\n",n);
            found++;
        }
        
        
        /* code */
    }
    
}