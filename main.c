#include<stdio.h>
#include"types.h"
#include"view.h" 
#include"edit.h"  
#include<string.h> 

int main(int argc,char*argv[])
{
    if(check_operation_type(argv)==e_view)
    {
        File vfile;
        printf("View Operation is successfully selected\n");
        if(read_and_validate(argv,&vfile)==e_success)
        {
            printf("Read and Validation Successfull\n");

            if(do_view_operation(&vfile)==e_success)
            {
                //printf("View option success\n");
            }
            else
            {
                printf("View option is not success\n");
                return e_failure;
            }
        }

        else
        {
            printf("Read and Vlidation Un-Successfull\n");
            return e_failure;
        }
    }
    else if(check_operation_type(argv)==e_edit)
    {
        Edit edit;
        printf("Edit Operation is successfully selected\n");

        if(read_and_validate_edit(argv,&edit)==e_success)
        {
             printf("Read and Validation Successfull\n");

            if(do_edit_operation(&edit)==e_success)
            {
                printf("Edit option success\n");
            }
            else
            {
                printf("Edit option is not success\n");
                return e_failure;
            }
        }
    }
    else if(check_operation_type(argv)==e_help)
    {
        //printf("_");
        printf("\nTo View  ---> ./a.out -v <file.mp3>\n");
        printf("\nTo Edit  ---> ./a.out -e <operation> <new_data> <file.mp3>\n");
        printf("                         <oprations>\n");
        printf("                              -t : To edit Title\n");
        printf("                              -y : To edit Year\n");
        printf("                              -A : To edit Album\n");
        printf("                              -a : To edit Artist\n");
        printf("                              -c : To edit Comment\n");
        printf("                              -g : To edit Genre\n");
       // printf("_\n");
    }
    else
    {
        printf("Pass correct arguments\n");
        printf("./a.out -h ---> For Help\n");
    }
    return e_success;
}
OperationType check_operation_type(char *argv[])
{
    if(argv[1]==NULL)
    {
        return e_unsupported;
    }
    if(strcmp(argv[1],"-v")==0)
        return e_view;
    else if(strcmp(argv[1],"-e")==0)
        return e_edit;
    else if(strcmp(argv[1],"-h")==0)
        return e_help;
    else
        return e_unsupported;
}