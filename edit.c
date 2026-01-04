#include<stdio.h>
#include<string.h>
#include"types.h"
#include"edit.h"

Status read_and_validate_edit(char*argv[],Edit*edit)
{
    if(argv[1]==NULL || argv[2]==NULL || argv[3]==NULL ||argv[4]==NULL) 
    {
        printf("pass correct arguments\n");
        return e_failure;
    }
    if(strstr(argv[2],"-t"))
    {
        strcpy(edit->user_tag,"TIT2");
        printf("%s\n",edit->user_tag);
    }
    else if(strstr(argv[2],"-y"))
    {
        strcpy(edit->user_tag,"TYER");
        printf("%s\n",edit->user_tag);
    }
    else if(strstr(argv[2],"-a"))
    {
        strcpy(edit->user_tag,"TPE1");
        printf("%s\n",edit->user_tag);
    }
    else if(strstr(argv[2],"-A"))
    {
        strcpy(edit->user_tag,"TALB");
        printf("%s\n",edit->user_tag);
    }
    else if(strstr(argv[2],"-c"))
    {
        strcpy(edit->user_tag,"COMM");
        printf("%s\n",edit->user_tag);
    }
    else if(strstr(argv[2],"-g"))
    {
        strcpy(edit->user_tag,"TCON");
        printf("%s\n",edit->user_tag);
    }
    else
    {
        printf("Pass correct arguments\n");
        return e_failure;
    }

    strcpy(edit->user_data,argv[3]);
    if(argv[4]!=NULL)
    {
        if(strstr(argv[4],".mp3"))
        {
            printf(".mp3 is present in cla\n");
            strcpy(edit->src_name,argv[4]);
        }
        else
            return e_failure;
    }
    return e_success;
        
}

Status do_edit_operation(Edit *edit)
{
    
    if(open_file_edit(edit)==e_success)
    {
        printf("File opened successfully\n");
    }
    else
    {
        printf("File opened successfully\n");
        return e_failure;
    }
    if(read_and_edit_data(edit)==e_success)
    {
         printf("Edit is success\n");
         remove(edit->src_name);
         rename("temp.mp3",edit->src_name);
    }
    else
    {
        printf("Edit is not success\n");
    }

    return e_success;

}
Status open_file_edit(Edit*edit)
{
    edit->fptr_src=fopen(edit->src_name,"r");
    edit->fptr_temp=fopen("temp.mp3","w");
    return e_success;
}
Status read_and_edit_data(Edit*edit)
{
    char buffer[11];
    fread(buffer,10,1,edit->fptr_src);
    fwrite(buffer,10,1,edit->fptr_temp); //copy 10 header bytes to temp.mp3

    char tag[5],flag[3];
    int size;


    while(1)
    {
        fread(tag,4,1,edit->fptr_src);
        tag[4]='\0';
        printf("%s\n",tag);
        int og_size;
        fread(&og_size,4,1,edit->fptr_src);
        size=og_size;
        endianness(&size);
        printf("%d\n",size);
        fread(flag,3,1,edit->fptr_src); 

        char data[size];
        fread(data,size-1,1,edit->fptr_src);
        data[size-1]='\0';
        printf("%s\n",data);

        if(strcmp(tag,edit->user_tag)==0)
        {
            int og_new_size=strlen(edit->user_data)+1;
            int new_size=og_new_size;
            char new_data[new_size];
            strcpy(new_data,edit->user_data);
            endianness(&og_new_size);

            fwrite(tag,4,1,edit->fptr_temp);
            fwrite(&og_new_size,4,1,edit->fptr_temp);
            fwrite(flag,3,1,edit->fptr_temp);
            fwrite(new_data,new_size-1,1,edit->fptr_temp);
            
            break;
        }
        else
        {   
            fwrite(tag,4,1,edit->fptr_temp);
            fwrite(&og_size,4,1,edit->fptr_temp);
            fwrite(flag,3,1,edit->fptr_temp);
            fwrite(data,size-1,1,edit->fptr_temp);
        }
    }

    char ch;
    while(fread(&ch,1,1,edit->fptr_src))
    {
        fwrite(&ch,1,1,edit->fptr_temp);
    }
    fclose(edit->fptr_src);
    fclose(edit->fptr_temp);

    return e_success;
}
Status endianness(int*ptr)
{
    char*ptr1=(char*)ptr;
    int size=sizeof(int);
    for(int i=0;i<size/2;i++)
    {
        char temp=ptr1[i];
        ptr1[i]=ptr1[size-1-i];
        ptr1[size-1-i]=temp;
    }
    return e_success;
}