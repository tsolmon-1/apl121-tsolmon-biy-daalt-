
#include <stdio.h>
#include <windows.h>

#define MAX 20

typedef struct {
    int id;
    char name[60];
    char position[60];
    double hourlyRate;
    double deduction;
    double hours[7];
} Employee;

void showMenu(void);
void addEmployee(Employee employees[], int *count);
void showEmployees(Employee employees[], int count);

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Employee employees[MAX] = {0};
    int count = 0, choice = -1, ch;

    do {
        showMenu();
        printf("Сонголт: ");

        if (scanf("%d", &choice) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            if (ch == EOF) break;
            printf("Тоогоор оруулна уу!\n");
            continue;
        }

        switch (choice) {
            case 1: addEmployee(employees, &count); break;
            case 2: showEmployees(employees, count); break;
            case 3: printf("Ажилтан хайх\n"); break;
            case 4: printf("Цалингаар эрэмбэлэх\n"); break;
            case 5: printf("Цалингийн дэлгэрэнгүй\n"); break;
            case 0: printf("Программ дууслаа.\n"); break;
            default: printf("0-5 хооронд сонгоно уу!\n");
        }
    } while (choice != 0);

    return 0;
}

void showMenu(void)
{
    printf("\n=== АЖИЛЧДЫН ЦАГ БҮРТГЭЛ ===\n");
    printf("1. Ажилтан нэмэх\n");
    printf("2. Жагсаалт харах\n");
    printf("3. Ажилтан хайх\n");
    printf("4. Цалингаар эрэмбэлэх\n");
    printf("5. Цалингийн дэлгэрэнгүй\n");
    printf("0. Гарах\n");
}

void addEmployee(Employee employees[], int *count)
{
    if (*count == MAX) {
        printf("Бүртгэл дүүрсэн!\n");
        return;
    }

    Employee e = {0};
    int ch;

    printf("Ажилтны ID: ");

    if (scanf("%d", &e.id) != 1 || e.id <= 0) {
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("ID эерэг бүхэл тоо байна.\n");
        return;
    }

    for (int i = 0; i < *count; i++) {
        if (employees[i].id == e.id) {
            printf("ID давхардсан!\n");
            return;
        }
    }

    printf("Нэр: ");
    if (scanf(" %59[^\n]", e.name) != 1) return;
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    printf("Албан тушаал: ");
    if (scanf(" %59[^\n]", e.position) != 1) return;
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    employees[*count] = e;
    (*count)++;

    printf("Ажилтан амжилттай нэмэгдлээ.\n");
}

void showEmployees(Employee employees[], int count)
{
    if (count == 0) {
        printf("Бүртгэл байхгүй.\n");
        return;
    }

    printf("\nID | Нэр | Албан тушаал\n");

    for (int i = 0; i < count; i++) {
        printf("%d | %s | %s\n",
               employees[i].id,
               employees[i].name,
               employees[i].position);
    }
}
