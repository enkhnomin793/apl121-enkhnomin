#include <stdio.h>
#include <string.h>

#define MAX_DAYS 100
#define FILE_NAME "data/weather.txt"

typedef struct {
    char date[15];
    double celsius;
    double fahrenheit;
    double wind;
    char category[20];
    char clothes[50];
    char note[100];
} WeatherRecord;

// Прототипүүд (8 хэрэглэгчийн функц)
void loadData(WeatherRecord records[], int *count);
void saveData(WeatherRecord records[], int count);
void classifyWeather(WeatherRecord *rec);
void addRecord(WeatherRecord records[], int *count);
void displayAll(WeatherRecord records[], int count);
void searchByDate(WeatherRecord records[], int count);
void sortByTemp(WeatherRecord records[], int count);
double sumTempsRecursive(WeatherRecord records[], int n);

int main() {
    WeatherRecord records[MAX_DAYS];
    int count = 0, choice;
    loadData(records, &count);

    do {
        printf("\n=== ЦАГ АГААРЫН ТЭМДЭГЛЭЛ ===\n");
        printf("1. Нэмэх  2. Харах  3. Огноогоор хайх\n");
        printf("4. Хүйтнээр эрэмбэлэх  5. Дундаж хэм  0. Гарах\nСонголт: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
        }
        switch (choice) {
            case 1: addRecord(records, &count); break;
            case 2: displayAll(records, count); break;
            case 3: searchByDate(records, count); break;
            case 4: sortByTemp(records, count); break;
            case 5:
                if (count > 0) printf("Дундаж хэм: %.2f C\n", sumTempsRecursive(records, count) / count);
                else printf("Бүртгэл хоосон байна.\n");
                break;
            case 0: saveData(records, count); printf("Хадгалаад гарлаа.\n"); break;
            default: printf("Буруу сонголт!\n");
        }
    } while (choice != 0);
    return 0;
}

void classifyWeather(WeatherRecord *rec) {
    rec->fahrenheit = rec->celsius * 9.0 / 5.0 + 32.0;
    if (rec->celsius >= 0) { strcpy(rec->category, "warm"); strcpy(rec->clothes, "jacket"); }
    else if (rec->celsius >= -10) { strcpy(rec->category, "cool"); strcpy(rec->clothes, "jacket & scarf"); }
    else if (rec->celsius >= -20) { strcpy(rec->category, "cold"); strcpy(rec->clothes, "winter jacket"); }
    else if (rec->celsius >= -30) { strcpy(rec->category, "verycold"); strcpy(rec->clothes, "winter jacket & scarf"); }
    else { strcpy(rec->category, "extremelycold"); strcpy(rec->clothes, "jacket, scarf, gloves, hat"); }
}

void addRecord(WeatherRecord records[], int *count) {
    if (*count >= MAX_DAYS) { printf("Санах ой дүүрсэн!\n"); return; }
    printf("Огноо (YYYY-MM-DD): "); scanf("%14s", records[*count].date);
    do {
        printf("Температур (-50 to 60 C): ");
        if (scanf("%lf", &records[*count].celsius) != 1) { while (getchar() != '\n'); records[*count].celsius = -999; }
    } while (records[*count].celsius < -50 || records[*count].celsius > 60);
    printf("Салхи (м/с): "); scanf("%lf", &records[*count].wind);
    printf("Тэмдэглэл (зайгүй): "); scanf("%99s", records[*count].note);
    classifyWeather(&records[*count]);
    (*count)++;
    printf("Амжилттай нэмэгдлээ!\n");
}

void displayAll(WeatherRecord records[], int count) {
    printf("\n%-12s %-7s %-7s %-6s %-15s %-25s\n", "Огноо", "C", "F", "Салхи", "Ангилал", "Тэмдэглэл");
    for (int i = 0; i < count; i++)
        printf("%-12s %-7.1f %-7.1f %-6.1f %-15s %-25s\n", records[i].date, records[i].celsius, records[i].fahrenheit, records[i].wind, records[i].category, records[i].note);
}

void searchByDate(WeatherRecord records[], int count) {
    char target[15]; int found = 0;
    printf("Хайх огноо (YYYY-MM-DD): "); scanf("%14s", target);
    for (int i = 0; i < count; i++) {
        if (strcmp(records[i].date, target) == 0) {
            printf("Олдлоо: %s | %.1f C | %s | %s\n", records[i].date, records[i].celsius, records[i].category, records[i].note);
            found = 1;
        }
    }
    if (!found) printf("Тухайн огноотой бүртгэл олдсонгүй.\n");
}

void sortByTemp(WeatherRecord records[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (records[j].celsius > records[j + 1].celsius) {
                WeatherRecord temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
    printf("Хамгийн хүйтнээс нь эрэмбэллээ!\n");
    displayAll(records, count);
}

double sumTempsRecursive(WeatherRecord records[], int n) {
    if (n <= 0) return 0;
    return records[n - 1].celsius + sumTempsRecursive(records, n - 1);
}

void saveData(WeatherRecord records[], int count) {
    FILE *fp = fopen(FILE_NAME, "w");
    if (!fp) { printf("Файл хадгалахад алдаа гарлаа!\n"); return; }
    fprintf(fp, "%d\n", count);
    for (int i = 0; i < count; i++)
        fprintf(fp, "%s %.2f %.2f %.2f %s %s %s\n", records[i].date, records[i].celsius, records[i].fahrenheit, records[i].wind, records[i].category, records[i].clothes, records[i].note);
    fclose(fp);
}

void loadData(WeatherRecord records[], int *count) {
    FILE *fp = fopen(FILE_NAME, "r");
    if (!fp) return;
    if (fscanf(fp, "%d", count) != 1) { fclose(fp); return; }
    for (int i = 0; i < *count; i++)
        fscanf(fp, "%14s %lf %lf %lf %19s %49s %99s", records[i].date, &records[i].celsius, &records[i].fahrenheit, &records[i].wind, records[i].category, records[i].clothes, records[i].note);
    fclose(fp);
}
