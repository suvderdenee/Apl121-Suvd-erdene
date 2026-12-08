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

/* Ажилтан нэмэх, харах */
double totalHours(const double hours[], int n);          /* рекурсив */
double grossSalary(const Employee *e);
double netSalary(const Employee *e);
void addEmployee(Employee list[], int *count);
void listEmployees(const Employee list[], int count);
int findById(const Employee list[], int count, int id);
void editHours(Employee *e);

/* Хайлт */
void searchById(const Employee list[], int count);
void searchByName(const Employee list[], int count);

/* Файл */
void loadFromFile(Employee list[], int *count);
void saveToFile(const Employee list[], int count);

/* Цалингийн хуудас */
void printPayslip(const Employee *e);
void payslipMenu(const Employee list[], int count);

/* Эрэмбэлэлт */
void swapEmployees(Employee *a, Employee *b);
void sortEmployees(Employee list[], int count);

/* Цаг засах, илүү цаг, устгах */
void editEmployeeHours(Employee list[], int count);
void showOvertime(const Employee list[], int count);
void deleteEmployee(Employee list[], int *count);

/* ================================================================ */

int main(void) {
    Employee list[MAX_EMPLOYEES];
    int count = 0;
    int choice;

    loadFromFile(list, &count);

    do {
        printMenu();
        choice = readInt("Сонголт: ", 0, 10);

        switch (choice) {
            case 1:  addEmployee(list, &count);           break;
            case 2:  listEmployees(list, count);          break;
            case 3:  searchById(list, count);             break;
            case 4:  searchByName(list, count);           break;
            case 5:  editEmployeeHours(list, count);      break;
            case 6:  payslipMenu(list, count);            break;
            case 7:  sortEmployees(list, count);          break;
            case 8:  showOvertime(list, count);           break;
            case 9:  deleteEmployee(list, &count);        break;
            case 10: saveToFile(list, count);             break;
            case 0:  saveToFile(list, count);
                     printf("Баяртай!\n");                break;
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

/* ===================== Ажилтан нэмэх, харах ===================== */

/* РЕКУРСИВ: эхний n өдрийн цагийн нийлбэр.
 * Суурь тохиолдол: n == 0 бол 0.
 * Алхам: сүүлийн өдрийн цаг + үлдсэн (n-1) өдрийн нийлбэр. */
double totalHours(const double hours[], int n) {
    if (n == 0) {
        return 0;
    }
    return hours[n - 1] + totalHours(hours, n - 1);
}

/* №1-ийн томьёо: 40 цаг хүртэл энгийн, илүү цагийг 1.5 дахин. */
double grossSalary(const Employee *e) {
    double hours = totalHours(e->hours, DAYS);
    if (hours > NORMAL_HOURS) {
        return NORMAL_HOURS * e->rate + (hours - NORMAL_HOURS) * e->rate * OVERTIME_RATE;
    }
    return hours * e->rate;
}

double netSalary(const Employee *e) {
    double gross = grossSalary(e);
    return gross - gross * e->deduction / 100;
}

/* Массив болон тоолуурыг ЗААГЧААР авч өөрчилнө. */
void addEmployee(Employee list[], int *count) {
    char name[NAME_LEN];
    int id;

    if (*count >= MAX_EMPLOYEES) {
        printf("Бүртгэл дүүрсэн байна (%d).\n", MAX_EMPLOYEES);
        return;
    }

    id = readInt("ID (1–99999): ", 1, 99999);
    if (findById(list, *count, id) != -1) {
        printf("%d ID-тай ажилтан аль хэдийн байна.\n", id);
        return;
    }

    do {
        printf("Нэр: ");
        readLine(name, NAME_LEN);
        if (strlen(name) == 0) {
            printf("Нэр хоосон байж болохгүй.\n");
        }
    } while (strlen(name) == 0);

    Employee *e = &list[*count];
    e->id = id;
    strcpy(e->name, name);
    e->rate = readDouble("Цагийн хөлс (₮): ", 0, 1000000);
    e->deduction = readDouble("Суутгалын хувь (0–100): ", 0, 100);
    editHours(e);

    (*count)++;
    printf("Ажилтан нэмэгдлээ. Нийт: %d\n", *count);
}

void listEmployees(const Employee list[], int count) {
    if (count == 0) {
        printf("Бүртгэлд ажилтан алга.\n");
        return;
    }
    printf("\nID | Нэр | Цагийн хөлс | Нийт цаг | Нийт цалин | Гар дээр\n");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d | %s | %.2f | %.2f | %.2f | %.2f\n",
               list[i].id, list[i].name, list[i].rate,
               totalHours(list[i].hours, DAYS),
               grossSalary(&list[i]), netSalary(&list[i]));
    }
}

/* Шугаман хайлт: олдвол индекс, олдохгүй бол -1. */
int findById(const Employee list[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Нэг ажилтны struct-ийг ЗААГЧААР авч 7 өдрийн цагийг өөрчилнө. */
void editHours(Employee *e) {
    char prompt[64];
    for (int day = 0; day < DAYS; day++) {
        snprintf(prompt, sizeof(prompt), "%d-р өдрийн ажилласан цаг (0–24): ", day + 1);
        e->hours[day] = readDouble(prompt, 0, 24);
    }
}

/* ========================= Хайлт ========================= */

void searchById(const Employee list[], int count) {
    int id = readInt("Хайх ID: ", 1, 99999);
    int index = findById(list, count, id);
    if (index == -1) {
        printf("%d ID-тай ажилтан олдсонгүй.\n", id);
    } else {
        printPayslip(&list[index]);
    }
}

/* Нэрийн хэсгээр хайна (strstr): «Бат» гэвэл «Батболд», «Батзаяа» хоёулаа олдоно. */
void searchByName(const Employee list[], int count) {
    char key[NAME_LEN];
    int found = 0;

    printf("Хайх нэр (хэсэг нь ч болно): ");
    readLine(key, NAME_LEN);
    if (strlen(key) == 0) {
        printf("Хоосон нэрээр хайх боломжгүй.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (strstr(list[i].name, key) != NULL) {
            printf("%d | %s | Нийт цаг: %.2f | Гар дээр: %.2f\n",
                   list[i].id, list[i].name,
                   totalHours(list[i].hours, DAYS), netSalary(&list[i]));
            found++;
        }
    }
    if (found == 0) {
        printf("\"%s\" нэртэй ажилтан олдсонгүй.\n", key);
    }
}

/* ========================= Файл ========================= */

/* Мөр бүр: id rate deduction h1 h2 h3 h4 h5 h6 h7 нэр
 * Нэр хоосон зайтай байж болох тул мөрийн төгсгөлд %[^\n]-ээр уншина. */
void loadFromFile(Employee list[], int *count) {
    FILE *fp = fopen(DATA_FILE, "r");
    *count = 0;

    if (fp == NULL) {
        printf("%s файл олдсонгүй. Хоосон бүртгэлээр эхэллээ.\n", DATA_FILE);
        return;
    }

    while (*count < MAX_EMPLOYEES) {
        Employee *e = &list[*count];
        int read = fscanf(fp, "%d %lf %lf %lf %lf %lf %lf %lf %lf %lf %49[^\n]",
                          &e->id, &e->rate, &e->deduction,
                          &e->hours[0], &e->hours[1], &e->hours[2], &e->hours[3],
                          &e->hours[4], &e->hours[5], &e->hours[6], e->name);
        if (read != 11) {
            break;
        }
        (*count)++;
    }
    fclose(fp);
    printf("%s файлаас %d ажилтан ачааллаа.\n", DATA_FILE, *count);
}

void saveToFile(const Employee list[], int count) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("Алдаа: %s файлд бичиж чадсангүй. Программыг bd2/ хавтаснаас ажиллуулна уу.\n",
               DATA_FILE);
        return;
    }
    for (int i = 0; i < count; i++) {
        const Employee *e = &list[i];
        fprintf(fp, "%d %.2f %.2f", e->id, e->rate, e->deduction);
        for (int day = 0; day < DAYS; day++) {
            fprintf(fp, " %.2f", e->hours[day]);
        }
        fprintf(fp, " %s\n", e->name);
    }
    fclose(fp);
    printf("%d ажилтан %s файлд хадгалагдлаа.\n", count, DATA_FILE);
}

/* ===================== Цалингийн хуудас ===================== */

/* №1-ийн бүх гаралтыг нэг ажилтанд зориулсан цалингийн хуудас болгов. */
void printPayslip(const Employee *e) {
    double hours = totalHours(e->hours, DAYS);
    double overtime = hours > NORMAL_HOURS ? hours - NORMAL_HOURS : 0;
    double gross = grossSalary(e);
    int maxDay = 0;

    for (int day = 1; day < DAYS; day++) {
        if (e->hours[day] > e->hours[maxDay]) {
            maxDay = day;
        }
    }

    printf("\n------ ЦАЛИНГИЙН ХУУДАС ------\n");
    printf("ID: %d\nНэр: %s\n", e->id, e->name);
    printf("Өдөр | Ажилласан цаг\n");
    for (int day = 0; day < DAYS; day++) {
        printf("%d | %.2f\n", day + 1, e->hours[day]);
    }
    printf("Нийт ажилласан цаг: %.2f\n", hours);
    printf("Илүү цаг: %.2f\n", overtime);
    printf("Хамгийн их ажилласан өдөр: %d (%.2f цаг)\n", maxDay + 1, e->hours[maxDay]);
    printf("Цагийн хөлс: %.2f\n", e->rate);
    printf("Нийт цалин: %.2f\n", gross);
    printf("Суутгал (%.1f%%): %.2f\n", e->deduction, gross - netSalary(e));
    printf("Гар дээр ирэх цалин: %.2f\n", netSalary(e));
    printf("------------------------------\n");
}

void payslipMenu(const Employee list[], int count) {
    int id = readInt("Цалингийн хуудас гаргах ID: ", 1, 99999);
    int index = findById(list, count, id);
    if (index == -1) {
        printf("%d ID-тай ажилтан олдсонгүй.\n", id);
    } else {
        printPayslip(&list[index]);
    }
}

/* ========================= Эрэмбэлэлт ========================= */

/* Хоёр struct-ийг заагчаар солино. */
void swapEmployees(Employee *a, Employee *b) {
    Employee temp = *a;
    *a = *b;
    *b = temp;
}

/* Бөмбөлөгөн эрэмбэлэлт: 1 — цалингаар буурахаар, 2 — нэрээр (strcmp). */
void sortEmployees(Employee list[], int count) {
    if (count < 2) {
        printf("Эрэмбэлэхэд дор хаяж 2 ажилтан хэрэгтэй.\n");
        return;
    }
    int mode = readInt("1 — цалингаар (их → бага), 2 — нэрээр (А → Я): ", 1, 2);

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            int needSwap;
            if (mode == 1) {
                needSwap = grossSalary(&list[j]) < grossSalary(&list[j + 1]);
            } else {
                needSwap = strcmp(list[j].name, list[j + 1].name) > 0;
            }
            if (needSwap) {
                swapEmployees(&list[j], &list[j + 1]);
            }
        }
    }
    printf("Эрэмбэлэгдлээ.\n");
    listEmployees(list, count);
}

/* ================ Цаг засах, илүү цаг, устгах ================ */

void editEmployeeHours(Employee list[], int count) {
    int id = readInt("Цаг засах ажилтны ID: ", 1, 99999);
    int index = findById(list, count, id);
    if (index == -1) {
        printf("%d ID-тай ажилтан олдсонгүй.\n", id);
        return;
    }
    printf("%s-ийн цагийг шинээр оруулна.\n", list[index].name);
    editHours(&list[index]);
    printf("Шинэчлэгдлээ.\n");
}

void showOvertime(const Employee list[], int count) {
    int found = 0;
    printf("\n40 цагаас илүү ажилласан ажилтнууд:\n");
    for (int i = 0; i < count; i++) {
        double hours = totalHours(list[i].hours, DAYS);
        if (hours > NORMAL_HOURS) {
            printf("%d | %s | Нийт: %.2f | Илүү цаг: %.2f\n",
                   list[i].id, list[i].name, hours, hours - NORMAL_HOURS);
            found++;
        }
    }
    if (found == 0) {
        printf("Илүү цагтай ажилтан алга.\n");
    }
}

/* Устгасан ажилтны араас байгааг нэг байр урагшлуулж, тоолуурыг заагчаар багасгана. */
void deleteEmployee(Employee list[], int *count) {
    int id = readInt("Устгах ажилтны ID: ", 1, 99999);
    int index = findById(list, *count, id);
    if (index == -1) {
        printf("%d ID-тай ажилтан олдсонгүй.\n", id);
        return;
    }
    printf("%s устгагдлаа.\n", list[index].name);
    for (int i = index; i < *count - 1; i++) {
        list[i] = list[i + 1];
    }
    (*count)--;
}
