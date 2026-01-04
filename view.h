#ifndef VIEW_H
#define VIEW_H

typedef struct file
{
    char src_name[20];
    FILE*fptr_src;
}File;

OperationType check_operation_type(char *argv[]);
Status read_and_validate(char*argv[],File *vfile);
Status do_view_operation(File *vfile);
Status open_file(File *vfile);
Status read_and_print_data(File *vfile);
Status print_data(char*tag,char*data);
Status big_to_little(int*ptr);
#endif
