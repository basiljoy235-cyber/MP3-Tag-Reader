#include<stdio.h>
#include<string.h>
#include"types.h"
#include"view.h"

Status read_and_validate(char*argv[],File *vfile)
{
    if(argv[1]==NULL || argv[2]==NULL)
    {
        printf("Pass correct arguments\n");
        printf("./a.out -v sample.mp3---> For Viewing\n");
        printf("./a.out -e sample.mp3 --> For Editing\n");
        return e_failure;
    }
    if(argv[2]!=NULL)
    {
        if(strstr(argv[2],".mp3"))
        {
            // printf(".mp3 is present in CLA\n");
                strcpy(vfile->src_name,argv[2]);
             printf("%s\n",vfile->src_name);
        }
        else
        {
            //printf(".mp3 is not present CLA\n");
            return e_failure;
        }

    }
    return e_success;
}
Status do_view_operation(File *vfile)
{
    if(open_file(vfile)==e_success)
    {
        printf("MP3 File opened Successfully\n");
    }
    else
    {
        printf("Mp3 file not opened Successfully\n");
        return e_failure;
    }
    if(read_and_print_data(vfile)==e_success)
    {
        printf("Read and printing of mp3 is success\n");
    }
    else
    {
       printf("Read and printing of mp3 is not success\n");
        return e_failure;
    }
    return e_success;
}
Status open_file(File *vfile)
{
    vfile->fptr_src=fopen(vfile->src_name,"r");
    printf("%ld\n",ftell(vfile->fptr_src));
    if(vfile->fptr_src==NULL)
    {
        printf("mp3 file is not present\n");
        return e_failure;
    }
    fseek(vfile->fptr_src,10,SEEK_SET); //skip 10 header bytes;
    return e_success;
}
Status read_and_print_data(File *vfile)
{
    int i=0;
    printf("---------------------------------------------------------------------------------------------------------------\n");
    printf("---------------------------------------------------------------------------------------------------------------\n");
    printf("                                          SONG INFO 🎵\n");
    printf("---------------------------------------------------------------------------------------------------------------\n");
    while(i<6)
    {
        char tag[5];
        int size=0;

        fread(tag,4,1,vfile->fptr_src);
        tag[4]='\0';
        //printf("%s %d\n",tag,ftell(vfile->fptr_src));

        fread(&size,4,1,vfile->fptr_src);
        big_to_little(&size);
        //printf("%d\n",size);
        char data[size];

        fseek(vfile->fptr_src,3,SEEK_CUR);  
       // printf("%ld\n",ftell(vfile->fptr_src));

        fread(data,size-1,1,vfile->fptr_src);
        data[size-1]='\0';
        //printf("%s\n",data);
        if(print_data(tag,data)==e_success)
        {
            i++;
        }
    }
    printf("---------------------------------------------------------------------------------------------------------------\n");
    printf("---------------------------------------------------------------------------------------------------------------\n");
    return e_success;
}
Status big_to_little(int*ptr)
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
Status print_data(char*tag,char*data)
{
    if(strcmp(tag,"TIT2")==0)
    {
        printf("🎶 TITLE       : %s\n",data);
        return e_success;
    }
    else if(strcmp(tag,"TYER")==0)
    {
        printf("📆 YEAR        : %s\n",data);
        return e_success;
    }
    else if(strcmp(tag,"TALB")==0)
    {
        printf("📀 ALBUM       : %s\n",data);
        return e_success;
    }
    else if(strcmp(tag,"TPE1")==0)
    {
        printf("🎤 ARTIST      : %s\n",data);
        return e_success;
    }
    else if(strcmp(tag,"COMM")==0)
    {
        printf("📜 COMMENT     : %s\n",data);
        return e_success;
    }
    else if(strcmp(tag,"TCON")==0)
    {
        printf("📂 GENRE       : %s\n",data);
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
