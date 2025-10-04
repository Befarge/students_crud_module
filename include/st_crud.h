typedef struct {
    char name[20];
    char surname[20];
    unsigned age;
    unsigned course_num;
    unsigned id;
} student;

int create_student(const char *filename, const student *student);
student* get_student_by_id(const char *filename, const unsigned id, student* student);
int update_student_by_id(const char *filename, const student* student);
student* delete_student_by_id(const char *filename, const unsigned id, student* student);
long st_count(const char* filename);
void print_st(const student*);
