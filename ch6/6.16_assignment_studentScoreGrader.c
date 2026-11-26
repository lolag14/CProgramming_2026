#define _CRT_SECURE_NO_WARNINGS
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NAME_LENGTH 50
#define MIN_RECORDS 1000

typedef struct
{
    long registrationNo;
    char name[NAME_LENGTH];
    int korean;
    int english;
    int math;
    int total;
    double average;
    char grade;
} Student;

static int parse_long(const char *text, long *value)
{
    char *end;

    errno = 0;
    *value = strtol(text, &end, 10);
    return errno == 0 && end != text && *end == '\0';
}

static int parse_score(const char *text, int *score)
{
    long value;

    if (!parse_long(text, &value) || value < 0 || value > 100)
        return 0;

    *score = (int)value;
    return 1;
}

static char grade_for(double average)
{
    if (average >= 90.0)
        return 'A';
    if (average >= 80.0)
        return 'B';
    if (average >= 70.0)
        return 'C';
    if (average >= 60.0)
        return 'D';
    return 'F';
}

static int parse_student(char *line, Student *student)
{
    char *fields[5];
    char *separator;
    int i;

    line[strcspn(line, "\r\n")] = '\0';
    fields[0] = line;

    for (i = 0; i < 4; ++i)
    {
        separator = strchr(fields[i], '\t');
        if (separator == NULL)
            return 0;
        *separator = '\0';
        fields[i + 1] = separator + 1;
    }

    if (strchr(fields[4], '\t') != NULL || fields[1][0] == '\0' ||
        strlen(fields[1]) >= NAME_LENGTH ||
        !parse_long(fields[0], &student->registrationNo) ||
        !parse_score(fields[2], &student->korean) ||
        !parse_score(fields[3], &student->english) ||
        !parse_score(fields[4], &student->math))
        return 0;

    memcpy(student->name, fields[1], strlen(fields[1]) + 1);
    student->total = student->korean + student->english + student->math;
    student->average = student->total / 3.0;
    student->grade = grade_for(student->average);
    return 1;
}

static int compare_students(const void *left, const void *right)
{
    const Student *a = (const Student *)left;
    const Student *b = (const Student *)right;

    if (a->total != b->total)
        return a->total < b->total ? 1 : -1;
    if (a->registrationNo != b->registrationNo)
        return a->registrationNo < b->registrationNo ? -1 : 1;
    return 0;
}

#ifdef USE_BUBBLE_SORT
static void bubble_sort(Student students[], size_t count)
{
    size_t i;
    size_t j;

    for (i = 0; i + 1 < count; ++i)
        for (j = 0; j + 1 < count - i; ++j)
            if (compare_students(&students[j], &students[j + 1]) > 0)
            {
                Student temporary = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temporary;
            }
}
#endif

static void sort_students(Student students[], size_t count)
{
    if (count < 2)
        return;

#ifdef USE_BUBBLE_SORT
    bubble_sort(students, count);
#else
    qsort(students, count, sizeof(students[0]), compare_students);
#endif
}

static int read_students(const char *path, Student **students, size_t *count)
{
    FILE *input;
    char line[256];
    size_t capacity = 0;

    input = fopen(path, "r");
    if (input == NULL)
    {
        perror(path);
        return 0;
    }

    *students = NULL;
    *count = 0;
    while (fgets(line, sizeof(line), input) != NULL)
    {
        Student student;
        Student *grown;

        if (strchr(line, '\n') == NULL && !feof(input))
        {
            fprintf(stderr, "Input line is too long.\n");
            fclose(input);
            free(*students);
            return 0;
        }

        if (!parse_student(line, &student))
        {
            fprintf(stderr, "Invalid student record at line %lu.\n",
                    (unsigned long)(*count + 1));
            fclose(input);
            free(*students);
            return 0;
        }

        if (*count == capacity)
        {
            size_t newCapacity = capacity == 0 ? 128 : capacity * 2;
            if (newCapacity < capacity ||
                newCapacity > (size_t)-1 / sizeof(**students))
            {
                fprintf(stderr, "Too many student records.\n");
                fclose(input);
                free(*students);
                return 0;
            }

            grown = (Student *)realloc(*students, newCapacity * sizeof(**students));
            if (grown == NULL)
            {
                perror("realloc");
                fclose(input);
                free(*students);
                return 0;
            }
            *students = grown;
            capacity = newCapacity;
        }

        (*students)[(*count)++] = student;
    }

    if (ferror(input))
    {
        perror(path);
        fclose(input);
        free(*students);
        return 0;
    }
    fclose(input);
    return 1;
}

static int write_students(const char *path, const Student students[], size_t count)
{
    FILE *output = fopen(path, "w");
    size_t i;

    if (output == NULL)
    {
        perror(path);
        return 0;
    }

    if (fprintf(output, "Reg.NO\tname\tKOR\tENG\tMATH\ttotal\tavg\tgrade\n") < 0)
    {
        perror(path);
        fclose(output);
        return 0;
    }

    for (i = 0; i < count; ++i)
    {
        if (fprintf(output, "%ld\t%s\t%d\t%d\t%d\t%d\t%.2f\t%c\n",
                    students[i].registrationNo, students[i].name,
                    students[i].korean, students[i].english, students[i].math,
                    students[i].total, students[i].average, students[i].grade) < 0)
        {
            perror(path);
            fclose(output);
            return 0;
        }
    }

    if (fclose(output) != 0)
    {
        perror(path);
        return 0;
    }
    return 1;
}

static int generate_students(const char *path, size_t count)
{
    FILE *output;
    size_t *registrationNumbers;
    size_t i;

    if (count < MIN_RECORDS)
    {
        fprintf(stderr, "Generate at least %d records.\n", MIN_RECORDS);
        return 0;
    }
    if (count > (size_t)(LONG_MAX - 10000000L))
    {
        fprintf(stderr, "Record count is too large.\n");
        return 0;
    }
    if (count > (size_t)-1 / sizeof(*registrationNumbers))
    {
        fprintf(stderr, "Record count is too large.\n");
        return 0;
    }

    registrationNumbers = (size_t *)malloc(count * sizeof(*registrationNumbers));
    if (registrationNumbers == NULL)
    {
        perror("malloc");
        return 0;
    }

    srand((unsigned int)time(NULL));
    for (i = 0; i < count; ++i)
        registrationNumbers[i] = i;
    for (i = count; i > 1; --i)
    {
        size_t selected = (size_t)rand() % i;
        size_t temporary = registrationNumbers[i - 1];
        registrationNumbers[i - 1] = registrationNumbers[selected];
        registrationNumbers[selected] = temporary;
    }

    output = fopen(path, "w");
    if (output == NULL)
    {
        perror(path);
        free(registrationNumbers);
        return 0;
    }

    for (i = 0; i < count; ++i)
    {
        if (fprintf(output, "%ld\tStudent%05u\t%d\t%d\t%d\n",
                    10000000L + (long)registrationNumbers[i],
                    (unsigned int)rand() % 100000,
                    rand() % 101, rand() % 101, rand() % 101) < 0)
        {
            perror(path);
            fclose(output);
            free(registrationNumbers);
            return 0;
        }
    }

    if (fclose(output) != 0)
    {
        perror(path);
        free(registrationNumbers);
        return 0;
    }
    free(registrationNumbers);
    printf("Generated %lu student records in %s.\n",
           (unsigned long)count, path);
    return 1;
}

static void print_student(const Student *student)
{
    printf("Reg.NO: %ld, name: %s, KOR: %d, ENG: %d, MATH: %d, "
           "total: %d, avg: %.2f, grade: %c\n",
           student->registrationNo, student->name, student->korean,
           student->english, student->math, student->total,
           student->average, student->grade);
}

static int process_students(const char *inputPath, const char *outputPath,
                            const char *searchOption, const char *searchValue)
{
    Student *students;
    size_t count;
    size_t i;
    Student *match = NULL;
    clock_t start;
    clock_t finish;
    double elapsed;

    if (!read_students(inputPath, &students, &count))
        return 0;

    start = clock();
    sort_students(students, count);
    finish = clock();
    if (start == (clock_t)-1 || finish == (clock_t)-1)
    {
        fprintf(stderr, "Could not measure sorting time.\n");
        free(students);
        return 0;
    }
    elapsed = (double)(finish - start) / CLOCKS_PER_SEC;

    if (!write_students(outputPath, students, count))
    {
        free(students);
        return 0;
    }

#ifdef USE_BUBBLE_SORT
    printf("Sort: bubble sort, ");
#else
    printf("Sort: qsort, ");
#endif
    printf("%lu records in %.6f seconds.\n", (unsigned long)count, elapsed);

    if (searchOption != NULL)
    {
        for (i = 0; i < count; ++i)
        {
            if ((strcmp(searchOption, "--reg") == 0 &&
                 students[i].registrationNo == strtol(searchValue, NULL, 10)) ||
                (strcmp(searchOption, "--name") == 0 &&
                 strcmp(students[i].name, searchValue) == 0))
            {
                match = &students[i];
                break;
            }
        }
        if (match == NULL)
            printf("No matching student found.\n");
        else
            print_student(match);
    }

    free(students);
    return 1;
}

static int parse_count(const char *text, size_t *count)
{
    char *end;
    unsigned long value;

    errno = 0;
    value = strtoul(text, &end, 10);
    if (text[0] == '-' || errno != 0 || end == text || *end != '\0' ||
        value > (unsigned long)((size_t)-1))
        return 0;

    *count = (size_t)value;
    return 1;
}

int main(int argc, char *argv[])
{
    if (argc >= 3 && strcmp(argv[1], "generate") == 0)
    {
        size_t count = MIN_RECORDS;

        if (argc > 4 || (argc == 4 && !parse_count(argv[3], &count)))
        {
            fprintf(stderr, "Usage: %s generate <input-file> [record-count]\n", argv[0]);
            return 1;
        }
        return generate_students(argv[2], count) ? 0 : 1;
    }

    if ((argc == 4 || argc == 6) && strcmp(argv[1], "process") == 0)
    {
        const char *searchOption = NULL;
        const char *searchValue = NULL;

        if (argc == 6)
        {
            long registrationNo;

            if (strcmp(argv[4], "--reg") != 0 && strcmp(argv[4], "--name") != 0)
            {
                fprintf(stderr, "Search option must be --reg or --name.\n");
                return 1;
            }
            if (argv[5][0] == '\0' ||
                (strcmp(argv[4], "--reg") == 0 &&
                 !parse_long(argv[5], &registrationNo)))
            {
                fprintf(stderr, "Invalid search value.\n");
                return 1;
            }
            searchOption = argv[4];
            searchValue = argv[5];
        }

        return process_students(argv[2], argv[3], searchOption, searchValue) ? 0 : 1;
    }

    fprintf(stderr,
            "Usage:\n"
            "  %s generate <input-file> [record-count]\n"
            "  %s process <input-file> <output-file> [--reg number | --name name]\n",
            argv[0], argv[0]);
    return 1;
}
