
#include <stdio.h>
#include <windows.h>
#include <string.h>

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

double readNumber(double min, double max);
double totalHours(double hours[], int n);
void showSalary(Employee employees[], int count);

void searchEmployee(Employee employees[], int count);

double netSalary(Employee e);
void sortEmployees(Employee employees[], int count);

void saveEmployees(Employee employees[], int count);
int loadEmployees(Employee employees[]);


int readInteger(int *value);

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Employee employees[MAX] = {0};
    int count = 0, choice = -1;
    count = loadEmployees(employees);
    do {
        showMenu();
        printf("Сонголт: ");

   int result = readInteger(&choice);

if (result == -1) break;

if (result == 0) {
    printf("Зөвхөн бүхэл тоо оруулна уу!\n");
    continue;
}
        
        }

        switch (choice) {
            case 1: addEmployee(employees, &count); break;
            case 2: showEmployees(employees, count); break;
            case 3: searchEmployee(employees, count); break;           
            case 4: sortEmployees(employees, count); break;           
             case 5: showSalary(employees, count); break;
                        case 0: printf("Программ дууслаа.\n"); break;
            default: printf("0-5 хооронд сонгоно уу!\n");
        }
    } while (choice != 0);


    saveEmployees(employees, count);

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

  if (readInteger(&e.id) != 1 || e.id <= 0) {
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
    
    printf("Цагийн хөлс (1000-200000): ");
e.hourlyRate = readNumber(1000, 200000);
if (e.hourlyRate == -1) return;

printf("Суутгалын хувь (0-50): ");
e.deduction = readNumber(0, 50);
if (e.deduction == -1) return;

for (int i = 0; i < 7; i++) {
    printf("%d-р өдрийн цаг (0-16): ", i + 1);
    e.hours[i] = readNumber(0, 16);
    if (e.hours[i] == -1) return;
}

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
double readNumber(double min, double max)
{
    double value;
    int ch, valid;

    while (1) {
        valid = scanf("%lf", &value) == 1;

        while ((ch = getchar()) != '\n' && ch != EOF) {
            if (ch != ' ' && ch != '\t') valid = 0;
        }

        if (valid && value >= min && value <= max)
            return value;

        if (ch == EOF) return -1;

        printf("Алдаа! %.0f-%.0f хооронд оруулна уу: ",
               min, max);
    }
}

double totalHours(double hours[], int n)
{
    if (n == 0) return 0;

    return hours[n - 1] + totalHours(hours, n - 1);
}

void showSalary(Employee employees[], int count)
{
    if (count == 0) {
        printf("Бүртгэл байхгүй.\n");
        return;
    }

    for (int i = 0; i < count; i++) {

        Employee e = employees[i];

        double total = totalHours(e.hours, 7);
        double normal = total, overtime = 0;

        if (total > 40) {
            normal = 40;
            overtime = total - 40;
        }

        double gross = normal * e.hourlyRate
                     + overtime * e.hourlyRate * 1.5;

        double deduction = gross * e.deduction / 100;
        double net = gross - deduction;

        printf("\nID: %d | Нэр: %s\n", e.id, e.name);
        printf("Нийт цаг: %.2f\n", total);
        printf("Энгийн цаг: %.2f\n", normal);
        printf("Илүү цаг: %.2f\n", overtime);
        printf("Нийт цалин: %.2f төгрөг\n", gross);
        printf("Суутгал: %.2f төгрөг\n", deduction);
        printf("Гарт олгох: %.2f төгрөг\n", net);
    }
}
void searchEmployee(Employee employees[], int count)
{
    char key[64], idText[20];
    int ch, found = 0;

    if (count == 0) {
        printf("Бүртгэл байхгүй.\n");
        return;
    }

    

    printf("ID эсвэл нэр оруулна уу: ");
    if (fgets(key, sizeof(key), stdin) == NULL)
        return;

    int len = strlen(key);

    if (len > 0 && key[len - 1] == '\n')
        key[len - 1] = '\0';
    else if (!feof(stdin)) {
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Хайх утга хэт урт байна.\n");
        return;
    }

    if (strlen(key) == 0) {
        printf("Хайх утга хоосон байна.\n");
        return;
    }

    for (int i = 0; i < count; i++) {

        sprintf(idText, "%d", employees[i].id);

        if (strcmp(key, idText) == 0 ||
            strcmp(key, employees[i].name) == 0) {

            printf("%d | %s | %s\n",
                   employees[i].id,
                   employees[i].name,
                   employees[i].position);

            found = 1;
        }
    }

    if (found == 0)
        printf("Ажилтан олдсонгүй.\n");
}
double netSalary(Employee e)
{
    double total = totalHours(e.hours, 7);
    double gross;

    if (total > 40) {
        gross = 40 * e.hourlyRate
              + (total - 40) * e.hourlyRate * 1.5;
    } else {
        gross = total * e.hourlyRate;
    }

    return gross - gross * e.deduction / 100;
}

void sortEmployees(Employee employees[], int count)
{
    if (count == 0) {
        printf("Бүртгэл байхгүй.\n");
        return;
    }

    for (int i = 0; i < count - 1; i++) {

        for (int j = 0; j < count - 1 - i; j++) {

            if (netSalary(employees[j]) <
                netSalary(employees[j + 1])) {

                Employee temp = employees[j];

                employees[j] = employees[j + 1];

                employees[j + 1] = temp;
            }
        }
    }

    printf("\nID | Нэр | Гарт олгох цалин\n");

    for (int i = 0; i < count; i++) {

        printf("%d | %s | %.2f\n",
               employees[i].id,
               employees[i].name,
               netSalary(employees[i]));
    }
}


void saveEmployees(Employee employees[], int count)
{
    FILE *file = fopen("data/employees.txt", "w");

    if (file == NULL) {
        printf("Файл нээж чадсангүй.\n");
        return;
    }

    for (int i = 0; i < count; i++) {

        Employee e = employees[i];

        fprintf(file, "%d\n%s\n%s\n",
                e.id, e.name, e.position);

        fprintf(file, "%.17g %.17g\n",
                e.hourlyRate, e.deduction);

        for (int j = 0; j < 7; j++) {
            fprintf(file, "%.17g ", e.hours[j]);
        }

        fprintf(file, "\n");
    }

    if (fclose(file) == 0)
        printf("Мэдээлэл хадгалагдлаа.\n");
    else
        printf("Хадгалах үед алдаа гарлаа.\n");
}

int loadEmployees(Employee employees[])
{
    FILE *file = fopen("data/employees.txt", "r");

    if (file == NULL)
        return 0;

    int count = 0;

    while (count < MAX) {

        Employee e;

        if (fscanf(file, "%d", &e.id) != 1)
            break;

        if (fscanf(file, " %59[^\n]", e.name) != 1 ||
            fscanf(file, " %59[^\n]", e.position) != 1 ||
            fscanf(file, "%lf %lf",
                   &e.hourlyRate, &e.deduction) != 2)
            break;

        int j;

        for (j = 0; j < 7; j++) {
            if (fscanf(file, "%lf", &e.hours[j]) != 1)
                break;
        }

        if (j != 7)
            break;

        employees[count] = e;
        count++;
    }

    fclose(file);

    printf("%d ажилтан файлаас ачааллаа.\n", count);

    return count;
}
int readInteger(int *value)
{
    int ch, temp;
    int valid = scanf("%d", &temp);

    if (valid == EOF)
        return -1;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (ch != ' ' && ch != '\t')
            valid = 0;
    }
    if (valid == 1)
    *value = temp;
    return valid == 1;
}
