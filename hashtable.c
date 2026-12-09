// #include <stdio.h>
// struct bitcask
// {
//     char key[255];
//     long file_postion;
// } ;
// int main()
// {
//     struct bitcask arr[1000000];
//     FILE *fptr;
//     fptr=fopen("mydbfile.txt","r+");
//     long curr = ftell(fptr);
    
//     arr[0].file_postion=curr;
//     // write operation
    
//     //after write 
//     long  offset = ftell(fptr);
//     offset=offset-curr;
//     //
//     arr[0].offset=offset;

//     // read operation 
//     fseek (fptr,arr[0].offset,arr[0].start);

            



//     return 0;
// }