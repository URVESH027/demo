
#include <stdio.h>
#include <stdlib.h>

struct student {
    int sid;
    char name[30];
    float fees;
};

void addStudent();
void showStudents();
void searchStudent();
void deleteStudent();

int main() {
    int choice;

    while (1) {
        printf("\n\n===== STUDENT FILE MENU =====");
        printf("\n1. Add Student");
        printf("\n2. Show All Students");
        printf("\n3. Search Student by ID");
        printf("\n4. Delete Student by ID");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                showStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                exit(0);
            default:
                printf("\nInvalid choice!");
        }
    }

    return 0;
}
void addStudent() {
    FILE *fp;
    struct student s;

    fp = fopen("student.dat", "ab");   // append mode

    if (fp == NULL) {
        printf("File cannot be opened!\n");
        return;
    }

    printf("\nEnter student ID: ");
    scanf("%d", &s.sid);

    printf("Enter name: ");
    scanf("%s", s.name);

    printf("Enter fees: ");
    scanf("%f", &s.fees);

    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("\nStudent added successfully!\n");
}

void showStudents() {
    FILE *fp;
    struct student s;

    fp = fopen("student.dat", "rb");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n\nID\tName\tFees\n");
    printf("--------------------------\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("%d\t%s\t%.2f\n", s.sid, s.name, s.fees);
    }

    fclose(fp);
}
void searchStudent() {
    FILE *fp;
    struct student s;
    int id, found = 0;

    fp = fopen("student.dat", "rb");

    if (fp == NULL) {
        printf("\nNo file found!\n");
        return;
    }

    printf("\nEnter student ID to search: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.sid == id) {
            printf("\nStudent Found!");
            printf("\nID   : %d", s.sid);
            printf("\nName : %s", s.name);
            printf("\nFees : %.2f\n", s.fees);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nStudent not found!\n");
    }

    fclose(fp);
}
void deleteStudent() {
    FILE *fp, *temp;
    struct student s;
    int id, found = 0;

    fp = fopen("student.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL) {
        printf("\nNo file found!\n");
        return;
    }

    printf("\nEnter student ID to delete: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.sid != id) {
            fwrite(&s, sizeof(s), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("student.dat");
    rename("temp.dat", "student.dat");

    if (found)
        printf("\nStudent deleted successfully!\n");
    else
        printf("\nStudent not found!\n");
}