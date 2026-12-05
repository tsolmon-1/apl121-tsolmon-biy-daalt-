#include <stdio.h>

void showMenu(void);

int main(void)
{
    int choice = -1, ch;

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
            case 1: printf("Ажилтан нэмэх\n"); break;
            case 2: printf("Жагсаалт харах\n"); break;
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
