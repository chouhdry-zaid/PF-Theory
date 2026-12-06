/*
Programmer:Zaid
Section:BS-AI-1A
ROLL-NO;26k-0015
Program details:conveys game of life-- is a simple game which grows after several conditions
and here the 8 neighbours are fixed but as for avoiding the neighbours out of matrix we use 
the condition that i and j of neighbour element should be greater or equals to 0 and less than 
N.
*/
#include<stdio.h>
#include<stdlib.h>
int gen_count=1;
//recursive function for G generations and prints each generation
void convey_game(int **mat,int G,int N){
    //base case
    if (G<=0)
    {
        return;
        /* code */
    }else{
        int live,temp_i,temp_j;
        int neighbours[8][2]={
            {0,-1},
            {-1,0},
            {0,1},
            {1,0},
            {-1,-1},
            {-1,1},
            {1,-1},
            {1,1}
        };
        //allocating the matrix for next generation and initializing to 0.
        int **next_gen=(int **)calloc(N,sizeof(int *));
        for (int i = 0; i < N; i++)
        {
            next_gen[i]=(int *)calloc(N,sizeof(int));
            /* code */
        }
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j <N; j++)
            {
                live=0;
                for (int k = 0; k < 8; k++)
                {
                    //finding the indexes of neighbour element
                    temp_i=i+neighbours[k][0];
                    temp_j=j+neighbours[k][1];
                    if (temp_i>=0 && temp_i<N && temp_j>=0 && temp_j<N)
                    {
                        //checking that it is alive or dead
                        if (mat[temp_i][temp_j]==1)
                        {
                            live++;
                        }
                    }
                    
                }
                //deciding the next generation
                if (mat[i][j]==1)
                {
                    if (live==2 || live==3)
                    {
                        next_gen[i][j]=1;
                        /* code */
                    }
                    //if dead
                }else if(mat[i][j]==0){
                    if (live==3)
                    {
                        next_gen[i][j]=1;
                        /* code */
                    }
                }
                
            }
        }
        printf("--::Generation %d::--\n",gen_count++);
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j <N; j++)
            {
                printf("%d|",next_gen[i][j]);
                /* code */
            }
            printf("\n");
        }
        //recursive call
        convey_game(next_gen,G-1,N);
        for (int i = 0; i < N; i++)
        {

            free(next_gen[i]);
        }
        free(next_gen);

    }
    

}
int main(int argc,char *argv[]){
    int G,N;
    //taking input
    FILE *input=fopen(argv[1],"r");
    if (argc!=2)
    {
        printf("Invalid\n");
        return 1;
        /* code */
    }
    //assigning values
    fscanf(input,"%d",&N);
    fscanf(input,"%d",&G);
    //allocating memory for input 
    int **mat=(int **)malloc(N*sizeof(int *));
    for (int i = 0; i < N; i++)
    {
        mat[i]=(int *)malloc(N*sizeof(int));
        /* code */
    }
    //assigning values to a input matrix
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            fscanf(input,"%d",&mat[i][j]);
        }
    }
    fclose(input);
    //first call
    convey_game(mat,G,N);
    //freeing all allocated memory
    for (int i = 0; i < N; i++)
    {

        free(mat[i]);
    }
    free(mat);
    return 0;    
    
}
