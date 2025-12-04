#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int studentID;
    char fullName[100];
    char batch[20];
    char membershipType[10];
    char registrationDate[11];
    char dateOfBirth[11];
    char interestIn[10];
} Student;

Student *students = NULL;
int studentCount = 0;
int capacity = 0;

void errorExit(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(EXIT_FAILURE);
}

void loadDatabase(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return;

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    int records = fileSize / sizeof(Student);
    if (records == 0) { fclose(fp); return; }

    capacity = records;
    students = (Student*) malloc(sizeof(Student) * capacity);
    if (!students) errorExit("Memory allocation failed during loadDatabase.");

    studentCount = fread(students, sizeof(Student), records, fp);
    fclose(fp);
}

void saveDatabase(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Failed to open file for writing.\n");
        return;
    }

    fwrite(students, sizeof(Student), studentCount, fp);
    fclose(fp);
}

int findStudentIndex(int studentID) {
    for (int i = 0; i < studentCount; i++)
        if (students[i].studentID == studentID)
            return i;
    return -1;
}

void addStudent(Student s, const char *filename) {
    if (findStudentIndex(s.studentID) != -1) {
        printf("Student ID already exists.\n");
        return;
    }

    if (studentCount == capacity) {
        capacity = (capacity == 0) ? 4 : capacity * 2;
        Student *temp = realloc(students, sizeof(Student) * capacity);
        if (!temp) errorExit("Memory allocation failed in addStudent.");
        students = temp;
    }

    students[studentCount++] = s;
    saveDatabase(filename);
    printf("Student added successfully.\n");
}

void updateStudent(int studentID, const char *filename) {
    int idx = findStudentIndex(studentID);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("Enter new batch (CS/SE/Cyber Security/AI): ");
    scanf("%s", students[idx].batch);

    printf("Enter new membership type (IEEE/ACM): ");
    scanf("%s", students[idx].membershipType);

    saveDatabase(filename);
    printf("Student updated successfully.\n");
}

void deleteStudent(int studentID, const char *filename) {
    int idx = findStudentIndex(studentID);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }

    for (int i = idx + 1; i < studentCount; i++)
        students[i - 1] = students[i];

    studentCount--;
    saveDatabase(filename);
    printf("Student deleted successfully.\n");
}

void displayAllStudents() {
    if (studentCount == 0) {
        printf("No students registered.\n");
        return;
    }

    printf("ID\tName\tBatch\tMembership\tReg Date\tDOB\tInterest\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%d\t%s\t%s\t%s\t%s\t%s\t%s\n",
               students[i].studentID,
               students[i].fullName,
               students[i].batch,
               students[i].membershipType,
               students[i].registrationDate,
               students[i].dateOfBirth,
               students[i].interestIn);
    }
}

void generateBatchReport() {
    char batch[20], interest[10];

    printf("Enter batch (CS/SE/Cyber Security/AI): ");
    scanf("%s", batch);

    printf("Enter interest (IEEE/ACM/Both): ");
    scanf("%s", interest);

    int found = 0;

    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].batch, batch) == 0 &&
            (strcmp(students[i].interestIn, interest) == 0 ||
             strcmp(interest, "Both") == 0)) 
        {
            if (!found)
                printf("ID\tName\tBatch\tMembership\tReg Date\tDOB\tInterest\n");

            found = 1;

            printf("%d\t%s\t%s\t%s\t%s\t%s\t%s\n",
                   students[i].studentID,
                   students[i].fullName,
                   students[i].batch,
                   students[i].membershipType,
                   students[i].registrationDate,
                   students[i].dateOfBirth,
                   students[i].interestIn);
        }
    }

    if (!found) printf("No matching records found.\n");
}

int main() {
    char filename[] = "members.dat";
    loadDatabase(filename);

    int choice;

    do {
        printf("\n--- IEEE/ACM Membership Manager ---\n");
        printf("1. Register new student\n");
        printf("2. Update student\n");
        printf("3. Delete student\n");
        printf("4. View all students\n");
        printf("5. Generate batch-wise report\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // clear \n

        switch (choice) {
            case 1: {
                Student s;

                printf("Enter Student ID: ");
                scanf("%d", &s.studentID);
                getchar();

                printf("Enter Full Name: ");
                fgets(s.fullName, sizeof(s.fullName), stdin);
                s.fullName[strcspn(s.fullName, "\n")] = '\0';

                printf("Enter Batch (CS/SE/Cyber Security/AI): ");
                scanf("%s", s.batch);

                printf("Enter Membership Type (IEEE/ACM): ");
                scanf("%s", s.membershipType);

                printf("Enter Registration Date (YYYY-MM-DD): ");
                scanf("%s", s.registrationDate);

                printf("Enter Date of Birth (YYYY-MM-DD): ");
                scanf("%s", s.dateOfBirth);

                printf("Enter Interest (IEEE/ACM/Both): ");
                scanf("%s", s.interestIn);

                addStudent(s, filename);
                break;
            }

            case 2: {
                int id;
                printf("Enter Student ID to update: ");
                scanf("%d", &id);
                updateStudent(id, filename);
                break;
            }

            case 3: {
                int id;
                printf("Enter Student ID to delete: ");
                scanf("%d", &id);
                deleteStudent(id, filename);
                break;
            }

            case 4:
                displayAllStudents();
                break;

            case 5:
                generateBatchReport();
                break;

            case 6:
                free(students);
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 6);

    return 0;
}
