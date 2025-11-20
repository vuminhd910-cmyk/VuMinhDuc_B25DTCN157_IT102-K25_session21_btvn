#include <stdio.h>
#include <string.h>
#define MAX_STUDENTS 5
struct Student {
    char name[50];   
    int age;        
    float grade;     
};

 
void clean_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void searchStudentByName(const struct Student students[], int count, const char *search_name) {
    int found = 0;  
    
    printf("\n--- KET QUA TIM KIEM ---\n");

    for (int i = 0; i < count; i++) {
         
        if (strcasecmp(students[i].name, search_name) == 0) {
            printf("Da tim thay hoc sinh:\n");
            printf("  Ten: %s\n", students[i].name);
            printf("  Tuoi: %d\n", students[i].age);
            printf("  Diem trung binh (GPA): %.2f\n", students[i].grade);
            found = 1;  
            break;  
        }
    }

    if (!found) {
        printf("Khong tim thay hoc sinh nao co ten \"%s\".\n", search_name);
    }
    printf("--------------------------\n");
}

int main() {
     
    struct Student students[MAX_STUDENTS];
    int i;
    char search_term[50]; 
    printf("--- NHAP THONG TIN CHO %d HOC SINH ---\n", MAX_STUDENTS);

    for (i = 0; i < MAX_STUDENTS; i++) {
        printf("\n--- Nhap thong tin Hoc sinh thu %d ---\n", i + 1);
        printf("Nhap Ten hoc sinh: ");
        fgets(students[i].name, 50, stdin);
        clean_newline(students[i].name);
        printf("Nhap Tuoi: ");
        scanf("%d", &students[i].age);
        printf("Nhap Diem trung binh (GPA): ");
        scanf("%f", &students[i].grade);
        while (getchar() != '\n'); 
    }
    printf("\n--- TIM KIEM HOC SINH ---\n");
    printf("Nhap ten hoc sinh ban muon tim kiem: ");
    
    
    fgets(search_term, 50, stdin);
    clean_newline(search_term);

     
    searchStudentByName(students, MAX_STUDENTS, search_term);

    return 0;
}
