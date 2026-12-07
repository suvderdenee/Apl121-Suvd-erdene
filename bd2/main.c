/*
 * APL121 · Бие даалт №2 — Ажилчдын цаг бүртгэл
 * Бие даалт №1 (№16 Цагийн хөлс)-ийн үргэлжлэл.
 *
 * Компайл:  gcc -Wall -Wextra main.c -o main
 * Ажиллуулах (bd2/ хавтаснаас):  ./main
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 100
#define NAME_LEN 50
#define DAYS 7
#define NORMAL_HOURS 40.0
#define OVERTIME_RATE 1.5
#define DATA_FILE "data/employees.txt"

/* ---------- Өгөгдлийн бүтэц ---------- */
typedef struct {
    int id;                    /* Ажилтны ID (давхардахгүй) */
    char name[NAME_LEN];       /* Нэр */
    double rate;               /* Цагийн хөлс (₮) */
    double deduction;          /* Суутгалын хувь (0–100) */
    double hours[DAYS];        /* 1–7-р өдрийн ажилласан цаг */
} Employee;

/* ---------- Функцийн прототипүүд ---------- */
/* Оролт */
void readLine(char *buffer, int size);
int readInt(const char *prompt, int min, int max);
double readDouble(const char *prompt, double min, double max);

/* Цэс */
void printMenu(void);

/* ================================================================ */

int main(void) {
    Employee list[MAX_EMPLOYEES];
    int count = 0;
    int choice;

    (void)list;   /* дараагийн алхамд ашиглана */

    do {
        printMenu();
        choice = readInt("Сонголт: ", 0, 10);

        switch (choice) {
            case 1:  printf("Ажилтан нэмэх — хөгжүүлж байна\n");          break;
            case 2:  printf("Нийт ажилтан: %d\n", count);                  break;
            case 3:  printf("ID-аар хайх — хөгжүүлж байна\n");            break;
            case 4:  printf("Нэрээр хайх — хөгжүүлж байна\n");            break;
            case 5:  printf("Цаг засах — хөгжүүлж байна\n");              break;
            case 6:  printf("Цалингийн хуудас — хөгжүүлж байна\n");       break;
            case 7:  printf("Эрэмбэлэх — хөгжүүлж байна\n");              break;
            case 8:  printf("Илүү цагтай ажилтнууд — хөгжүүлж байна\n");  break;
            case 9:  printf("Ажилтан устгах — хөгжүүлж байна\n");         break;
            case 10: printf("Хадгалах — хөгжүүлж байна\n");               break;
            case 0:  printf("Баяртай!\n");                                 break;
        }
    } while (choice != 0);

    return 0;
}

/* ================= Оролт (буруу оролтод унахгүй) ================= */

/* Нэг мөр уншаад төгсгөлийн '\n'-ийг арилгана. */
void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        /* Оролт дууссан (EOF) — программыг аюулгүй зогсооно. */
        printf("\nОролт дууслаа. Программ зогслоо.\n");
        exit(0);
    }
    int len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        /* Мөр хэт урт байсан бол үлдсэнийг хаяна. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

/* min..max хооронд бүхэл тоо оролт авна. Үсэг, хоосон мөрийг дахин асууна. */
int readInt(const char *prompt, int min, int max) {
    char buffer[64];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);
        readLine(buffer, sizeof(buffer));
        value = strtol(buffer, &end, 10);
        if (end != buffer && *end == '\0' && value >= min && value <= max) {
            return (int)value;
        }
        printf("Буруу оролт! %d–%d хооронд бүхэл тоо оруулна уу.\n", min, max);
    }
}

/* min..max хооронд бодит тоо оролт авна. */
double readDouble(const char *prompt, double min, double max) {
    char buffer[64];
    char *end;
    double value;

    while (1) {
        printf("%s", prompt);
        readLine(buffer, sizeof(buffer));
        value = strtod(buffer, &end);
        if (end != buffer && *end == '\0' && value >= min && value <= max) {
            return value;
        }
        printf("Буруу оролт! %.0f–%.0f хооронд тоо оруулна уу.\n", min, max);
    }
}

/* ========================= Цэс ========================= */

void printMenu(void) {
    printf("\n========= АЖИЛЧДЫН ЦАГ БҮРТГЭЛ =========\n");
    printf(" 1. Ажилтан нэмэх\n");
    printf(" 2. Бүх ажилтныг харах\n");
    printf(" 3. ID-аар хайх\n");
    printf(" 4. Нэрээр хайх\n");
    printf(" 5. Ажилласан цаг засах\n");
    printf(" 6. Цалингийн хуудас\n");
    printf(" 7. Эрэмбэлэх (цалин / нэр)\n");
    printf(" 8. Илүү цагтай ажилтнууд\n");
    printf(" 9. Ажилтан устгах\n");
    printf("10. Хадгалах\n");
    printf(" 0. Хадгалаад гарах\n");
    printf("========================================\n");
}
