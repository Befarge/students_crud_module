#include "../include/st_crud.h"
#include <stdio.h>

int main(void) {
    char *filename = "../data/students.bin";
    
    student st;
    student *st_ptr = get_student_by_id(filename, 2, &st);

    if (st_ptr)
        print_st(st_ptr);
    else
        printf("No found a student with this id");

    return 0;
}

