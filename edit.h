#ifndef EDIT_H
#define EDIT_H

typedef struct _Edit
{
    char src_name[20];
    char user_tag[5];
    char user_data[50];
    FILE*fptr_src;
    FILE*fptr_temp;
}Edit;


Status read_and_validate_edit(char*argv[],Edit*edit);
Status do_edit_operation(Edit *edit);
Status open_file_edit(Edit*edit);
Status read_and_edit_data(Edit*edit);
Status print_data(char*tag,char*data);
Status endianness(int*ptr);

#endif