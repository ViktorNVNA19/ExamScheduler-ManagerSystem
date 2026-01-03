#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Максимален брой изпити и дължина на низовете
#define MAX_EXAMS 20
#define STRLEN 128

// Структура за изпита
typedef struct {
    char subject[50];
    char date[20];
    char time[10];
    char room[20];
    char teacher[50];
    int duration;
} Exam;

Exam exams[MAX_EXAMS];   // Масив, в който пазим всички изпити
int exam_count = 0;    // Брояч на текущите изпити


// Функция, която проверява дали вече има изпит по същото време
int check_conflict(char *date, char *time, int skip_index)
{
    for (int i = 0; i < exam_count; i++)
    {
        if (i == skip_index)
            continue;   // Прескачаме текущия изпит, ако редактираме

        // Сравняваме дата и час

        if (strcmp(exams[i].date, date) == 0 &&
            strcmp(exams[i].time, time) == 0)
        {
            return 1; // Има застъпване
        }
    }
    return 0; // Всичко е чисто
}

// Функция за добавяне на нов изпит

void add_exam()
{
    if (exam_count >= MAX_EXAMS)
    {
        printf("The exams have already reached the maximum number!\n");
        return;
    }

    Exam new_exam;
    // Четем данните от клавиатурата

    printf("Subject:\n ");
    scanf(" %[^\n]", new_exam.subject);

    printf("Date (YYYY-MM-DD):\n ");
    scanf("%s", new_exam.date);

    printf("Hour (HH-MM):\n ");
    scanf("%s", new_exam.time);

    printf("Hall:\n ");
    scanf("%s", new_exam.room);

    printf("Teacher:\n ");
    scanf(" %[^\n]", new_exam.teacher);

    printf("Duration:\n ");
    scanf("%d", &new_exam.duration);   // ← ТУК ЗАДЪЛЖИТЕЛНО "&"

    // Проверка за конфликт преди добавяне
    if (check_conflict(new_exam.date, new_exam.time, -1))
    {
        printf("An exam has already been added on this date and time!\n\n");
        return;
    }

    // Записваме новия изпит в масива
    exams[exam_count] = new_exam;
    exam_count++;

    printf("The exam is added successfully\n\n");
}

// Сортиране по дата
void sort_by_date()
{
    if (exam_count < 2)
    {
        printf("No more exams for sorting by date.\n\n");
        return;
    }

    for (int i = 0; i < exam_count - 1; i++)
    {
        for (int j = 0; j < exam_count - i - 1; j++)
        {
            // Сравняваме датите като низове
            if (strcmp(exams[j].date, exams[j + 1].date) > 0)
            {
                Exam temp = exams[j];
                exams[j] = exams[j + 1];
                exams[j + 1] = temp;
            }
        }
    }

    printf("The exams were sorted by date.\n\n");
}
// Сортиране по азбучен ред на предмета
void sort_by_subject()
{
    for (int i = 0; i < exam_count - 1; i++)
    {
        for (int j = 0; j < exam_count - i - 1; j++)
        {
            if (strcmp(exams[j].subject, exams[j + 1].subject) > 0)
            {
                Exam temp = exams[j];
                exams[j] = exams[j + 1];
                exams[j + 1] = temp;
            }
        }
    }

    printf("The exams were sorted by subject.\n");
}


// Подменю за показване на изпитите
void list_exams()
{
    if (exam_count == 0)
    {
        printf("No saved exams.\n\n");
        return;
    }

    int choice;


    while (1)
    {
        printf("\n--- Show exams---\n");
        printf("1. Show by order\n");
        printf("2. Sort by date\n");
        printf("3. Sort by subject\n");
        printf("4. Return to main menu\n");
        printf("Choose: ");
        scanf(" %d", &choice);

        if (choice == 1)
        {
            printf("\n--- Exams by order ---\n");
        }
        else if (choice == 2)
        {
            sort_by_date();
            printf("\n--- Exams by date) ---\n");
        }
        else if (choice == 3)
        {
            sort_by_subject();
            printf("\n--- Exams by subject ---\n");
        }
        else if (choice == 4)
        {
            return; // връщаме се към главното меню
        }
        else
        {
            printf("Invalid choice.\n");
            continue;
        }

       // Цикъл за извеждане на информацията на екрана
        for (int i = 0; i < exam_count; i++)
        {
            printf("\nExam %d:\n", i + 1);
            printf("Subject: %s\n", exams[i].subject);
            printf("Date: %s\n", exams[i].date);
            printf("Hour: %s\n", exams[i].time);
            printf("Hall: %s\n", exams[i].room);
            printf("Teacher: %s\n", exams[i].teacher);
            printf("Duration: %d minutes.\n", exams[i].duration);
        }
    }
}

//Записване във файл
void save_exam()
{
  FILE *file = fopen("exams.txt", "w");


   if (file == NULL)
    {
        printf("Error saving file!\n");
        return;
    }
    fprintf(file, "subject,date,time,room,teacher,duration\n");

     for (int i = 0; i < exam_count; i++)
    {
        // Слагаме заглавен ред във файла
        fprintf(file, "%s,%s,%s,%s,%s,%d\n",
                exams[i].subject,
                exams[i].date,
                exams[i].time,
                exams[i].room,
                exams[i].teacher,
                exams[i].duration);
    }

    fclose(file);
    printf("The exams have been saved successfully in exams.txt\n\n");

}

//Зареждане от файл
void load_exam()
{
    FILE *file = fopen("exams.txt", "r");
    if (file == NULL)
    {
        printf(" File could not be found.\n\n");
        return;
    }

    char line[256];
    exam_count = 0;


    fgets(line, sizeof(line), file); // Пропускаме заглавния ред

    while (fgets(line, sizeof(line), file))
    {

        line[strcspn(line, "\n")] = '\0';// Махаме новия ред

        // Парсваме данните разделени със запетая
        sscanf(line, "%49[^,],%19[^,],%9[^,],%19[^,],%49[^,],%d",
               exams[exam_count].subject,
               exams[exam_count].date,
               exams[exam_count].time,
               exams[exam_count].room,
               exams[exam_count].teacher,
               &exams[exam_count].duration);

        exam_count++;
        if (exam_count >= MAX_EXAMS) break;
    }

    fclose(file);
    printf("%d exams are loaded from exams.txt\n\n", exam_count);

}

// Търсене на изпит по име на предмет
void search_exam()
{
    if (exam_count == 0)
    {
        printf("No exams for search.\n\n");
        return;
    }

    char search[50];

    printf("\nType a subject for search: ");
    scanf(" %[^\n]", search);

    printf("\n=== Search results ===\n");

    int found = 0;

    for (int i = 0; i < exam_count; i++)
    {
        // Сравняваме двата низа (case-sensitive)
        if (strcmp(exams[i].subject, search) == 0)
        {
            found = 1;

            printf("Exam found №%d\n", i + 1);
            printf("Subject: %s\n", exams[i].subject);
            printf("data: %s\n", exams[i].date);
            printf("Hour: %s\n", exams[i].time);
            printf("Hall: %s\n", exams[i].room);
            printf("Teacher: %s\n", exams[i].teacher);
            printf("Duration: %d minutes\n", exams[i].duration);
        }
    }

    if (!found)
    {
        printf("No found exam for this subject.\n");
    }


}

// Изтриване на изпит по номер (index)
void delete_exam()
{
    if (exam_count == 0)
    {
        printf("No exams for deletion.\n\n");
        return;
    }

    int index;

    printf("Type the number of the exam for deletion(1 - %d): ", exam_count);
    scanf("%d", &index);

    if (index < 1 || index > exam_count)
    {
        printf("Invalid number.\n\n");
        return;
    }

    index--; // правим го 0-базиран

    // Преместваме всички изпити след този
    for (int i = index; i < exam_count - 1; i++)
    {
        exams[i] = exams[i + 1];
    }

    exam_count--;

    printf("The exam was deleted successfully!\n\n");
}

// Редакция на изпит
void edit_exam()
{
    if (exam_count == 0)
    {
        printf("No exams for edit.\n\n");
        return;
    }

    int index;

    // Показваме списъка
   for (int i = 0; i < exam_count; i++)
   {
    printf("[%d] %s | %s | %s\n",
           i + 1,
           exams[i].subject,
           exams[i].date,
           exams[i].teacher,
           exams[i].time);
   }

    printf(" (1 - %d): ", exam_count);
    scanf("%d", &index);

    if (index < 1 || index > exam_count)
    {
        printf("Invalid number.\n\n");
        return;
    }
    Exam new_exam;

    index--; // превръщаме в 0-базиран

    printf("\n--- Edit exam №%d ---\n", index + 1);

    printf("New subject(old: %s): ", exams[index].subject);
    scanf(" %[^\n]", exams[index].subject);

    printf("New date (old: %s): ", exams[index].date);
    scanf("%s", exams[index].date);

    printf("New hour (old: %s): ", exams[index].time);
    scanf("%s", exams[index].time);

    printf("New hall (old: %s): ", exams[index].room);
    scanf("%s", exams[index].room);

    printf("New teacher (old: %s): ", exams[index].teacher);
    scanf(" %[^\n]", exams[index].teacher);

    printf("New duration (old: %d): ", exams[index].duration);
    scanf("%d", &exams[index].duration);

    printf("The exam was edited successfully!\n\n");

    if (check_conflict(new_exam.date, new_exam.time, -1))
{
    printf("An exam has already been added on this date and time.!\n\n");
    return;
}

}






int main()
{
    int choice;

    while (1)
    {
        printf("\n=== EXAM SCHEDULER ===\n");
        printf("1. Add exam\n");
        printf("2. Show all exams\n");
        printf("3. Save exams\n");
        printf("4. Load exams\n");
        printf("5. Search for exam\n");
        printf("6. Delete exam\n");
        printf("7. Edit exam\n");
        printf("8. Exit\n");
        printf("Choice: ");

        scanf(" %d", &choice); // Прочитаме избора

        switch (choice)
        {
            case 1:
                add_exam();
                break;

            case 2:
                list_exams();
                break;

            case 3:
               save_exam();
                break;

            case 4:
               load_exam();
                break;

            case 5:
                search_exam();
                break;

            case 6:
                delete_exam();
                break;

            case 7:
                edit_exam();
                break;

            case 8:
                printf("Exited!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
                break;
        }
    }
}

