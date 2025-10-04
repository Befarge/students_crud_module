#include <stdio.h>
#include <stdlib.h>
#include "../include/st_crud.h"

int create_student(const char *filename, const student *st) {
    FILE *file = fopen(filename, "ab");

    if (!file) {
        return 1;
    }

    fwrite(st, sizeof(*st), 1, file);

    fclose(file);
    return 0;
}

student* get_student_by_id(const char* filename, const unsigned id, student* st) {
    FILE *file = fopen(filename, "rb");
    
    if (!file)
        return NULL;

    student *st_ptr = malloc(sizeof(*st_ptr));
    
    if (!st_ptr) {
        fclose(file);
        return NULL;
    }
    
    student* res_st = NULL;

    while (fread(st_ptr, sizeof(*st_ptr), 1, file) == 1) {
        if (st_ptr -> id == id) {
            *st = *st_ptr;
            res_st = st;
            break;
        }
    }

    
    free(st_ptr);
    fclose(file);
    return res_st;
}

int update_student_by_id(const char* filename, const student* st) {
    FILE *file = fopen(filename, "r+b");
    
    if (!file)
        return 1;

    student *st_ptr = malloc(sizeof(*st_ptr));

    if (!st_ptr) {
        fclose(file);
        return 2;
    }
    
    while (fread(st_ptr, sizeof(*st_ptr), 1, file) == 1) {
        if (st_ptr -> id == st -> id) {
            fseek(file, -sizeof(*st_ptr), SEEK_CUR);
            fwrite(st, sizeof(*st), 1, file);
            break;
        }
    }

    free(st_ptr);
    fclose(file);
    return 0;
}


student* delete_student_by_id(const char *filename, const unsigned id, student* st) {
    //Open file
    FILE *file = fopen(filename, "rb");
    if (!file)
        return NULL;

    //Check: student's count isn't equal a zero
    long p_c = st_count(filename);

    if (!p_c) {
        fclose(file);
        return NULL;
    }

    //Malloc a memory for student    
    student *st_ptr = malloc(sizeof(*st_ptr));
    if (!st_ptr) {
        fclose(file);
        return NULL;
    }

    //Find the student with the wanted id
    long pos_st_ptr = -1;
    while (fread(st_ptr, sizeof(*st_ptr), 1, file) == 1) {
        if (st_ptr -> id == id) {
            *st = *st_ptr;
            pos_st_ptr = ftell(file) / sizeof(*st_ptr);
            break;
        }
    }

    //Check: Student wasn't finded
    if (pos_st_ptr == -1) {
        free(st_ptr);
        fclose(file);
        return NULL;
    }


    //Read the students in 'st_ptr' without the deleted student
    if (p_c != 1) {
        rewind(file);


        //Realloc a memory for students that will be added in the new file
        if (p_c != 2) {
            student *st_ptr_new = realloc(st_ptr, p_c * sizeof(*st_ptr) - 1);

            if (!st_ptr_new) {
                fclose(file);
                return NULL;
            }
            st_ptr = st_ptr_new;
        }
        
        //Reading the students is before the deleted student
        if (pos_st_ptr != 1)
            fread(st_ptr, sizeof(*st_ptr), pos_st_ptr - 1, file);

        //Passing the deleted student
        fseek(file, sizeof(*st_ptr), SEEK_CUR);

        //Reading the students is after the deleted student
        if (pos_st_ptr != p_c)
            fread(st_ptr + pos_st_ptr - 1, sizeof(*st_ptr), p_c - pos_st_ptr, file);
    }
    fclose(file);

    //Reopen the file for clearing [and recording]
    file = fopen(filename, "wb");

    if (!file) {
        free(st_ptr);
        return NULL;
    }

    //If p_c == 1 then recordin isn't necessary
    if (p_c != 1)
        fwrite(st_ptr, sizeof(*st_ptr), p_c - 1, file);

    fclose(file);
    free(st_ptr);
    return st;
}

void print_st(const student* st) {
    printf (
        "name: %s\nsurname: %s\nage: %d\ncourse_num: %d\nid: %d\n",
        st -> name,
        st -> surname,
        st -> age,
        st -> course_num,
        st -> id
    );
}

long st_count(const char* filename) {
    FILE *file = fopen(filename, "rb");

    if (!file)
        return -1;

    fseek(file, 0, SEEK_END);
    long r = ftell(file);
    fclose(file);
    return r / sizeof(student);
}
