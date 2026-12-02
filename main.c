#define _CRT_SECURE_NO_WARNINGS   
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENT 40000   
#define MAX_K       10000  

typedef struct {
    int  id;
    char name[32];
    char gender;
    int  korean;
    int  english;
    int  math;
    int  total;
} Student;

Student origin[MAX_STUDENT];  
Student sorted[MAX_STUDENT];   
int n = 0;                    

long long cmp_count = 0;       

int cmp_name(const char* a, const char* b)
{
    cmp_count++;
    return strcmp(a, b);
}

void read_csv(const char* filename)
{
    FILE* fp = fopen(filename, "r");
    char line[256];

    if (fp == NULL) {
        printf("Cannot open file: %s\n", filename);
        exit(1);
    }

    fgets(line, sizeof(line), fp);  

    while (fgets(line, sizeof(line), fp) != NULL && n < MAX_STUDENT) {
        Student* s = &origin[n];
        if (sscanf(line, "%d,%31[^,],%c,%d,%d,%d",
            &s->id, s->name, &s->gender,
            &s->korean, &s->english, &s->math) == 6) {
            s->total = s->korean + s->english + s->math;
            n++;
        }
    }
    fclose(fp);
}

void print_student(Student* s)
{
    printf("ID      : %d\n", s->id);
    printf("Name    : %s\n", s->name);
    printf("Korean  : %d\n", s->korean);
    printf("English : %d\n", s->english);
    printf("Math    : %d\n", s->math);
    printf("Total   : %d\n\n", s->total);
}

int sequential_search(const char* name, int print)
{
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (cmp_name(name, origin[i].name) == 0) {
            found++;
            if (print) print_student(&origin[i]);
        }
    }
    return found;
}

void swap(Student* a, Student* b)
{
    Student t = *a;
    *a = *b;
    *b = t;
}

void quick_sort(int left, int right)
{
    if (left >= right) return;

    int mid = (left + right) / 2;
    swap(&sorted[mid], &sorted[right]);

    char pivot[32];
    strcpy(pivot, sorted[right].name);

    int i = left;
    for (int j = left; j < right; j++) {
        if (cmp_name(sorted[j].name, pivot) < 0) {
            swap(&sorted[i], &sorted[j]);
            i++;
        }
    }
    swap(&sorted[i], &sorted[right]);  

    quick_sort(left, i - 1);
    quick_sort(i + 1, right);
}

int binary_search(const char* name, int print)
{
    int low = 0, high = n - 1, pos = -1;

    while (low <= high) {
        int mid = (low + high) / 2;
        int c = cmp_name(name, sorted[mid].name);
        if (c == 0) { pos = mid; break; }
        else if (c < 0) high = mid - 1;
        else low = mid + 1;
    }
    if (pos == -1) return 0;   

    int start = pos, end = pos;
    while (start - 1 >= 0 && cmp_name(name, sorted[start - 1].name) == 0) start--;
    while (end + 1 < n && cmp_name(name, sorted[end + 1].name) == 0) end++;

    if (print) {
        for (int i = start; i <= end; i++) print_student(&sorted[i]);
    }
    return end - start + 1;
}

char search_list[MAX_K][32];

void make_search_list(void)
{
    srand(12345);  
    for (int i = 0; i < MAX_K; i++) {
        if (i % 5 == 4)
            sprintf(search_list[i], "NoName%d", i);
        else
            strcpy(search_list[i], origin[rand() % n].name);
    }
}

void show_search(const char* name)
{
    printf("===== Search name: %s =====\n", name);

    printf("[Sequential Search]\n");
    printf("Search Result\n");
    int a = sequential_search(name, 1);
    if (a == 0) printf("(not found)\n\n");

    printf("[Binary Search]\n");
    printf("Search Result\n");
    int b = binary_search(name, 1);
    if (b == 0) printf("(not found)\n\n");

    printf("Matches: sequential %d, binary %d -> %s\n\n",
        a, b, (a == b) ? "same" : "DIFFERENT!");
}

int main(int argc, char* argv[])
{
    const char* filename = (argc > 1) ? argv[1] : "dataset_id_ascending.csv";

    read_csv(filename);
    printf("Number of students: %d\n\n", n);

    memcpy(sorted, origin, sizeof(Student) * n);
    cmp_count = 0;
    quick_sort(0, n - 1);
    long long sort_cost = cmp_count;

    char input[64];
    while (1) {
        printf("Enter a name to search (just press Enter to skip): ");
        if (fgets(input, sizeof(input), stdin) == NULL) break;
        input[strcspn(input, "\r\n")] = '\0';   
        if (input[0] == '\0') break;
        printf("\n");
        show_search(input);
    }

    const char* demo[3] = { "Alaynna", "Seth", "Nobody" };
    for (int i = 0; i < 3; i++) show_search(demo[i]);

    int check_k[] = { 1, 5, 10, 15, 20, 25, 30, 50, 100, 200, 500, 1000, 5000, 10000 };
    int check_n = sizeof(check_k) / sizeof(check_k[0]);
    int ci = 0;

    make_search_list();

    long long seq_total = 0;
    long long bin_total = sort_cost;  
    int cross_k = -1;                  
    int mismatch = 0;

    printf("Quick Sort comparisons: %lld\n\n", sort_cost);
    printf("Comparison Results\n\n");
    printf("%-8s %-15s %-15s\n", "K", "Sequential", "Quick + Binary");
    printf("------------------------------------\n");

    for (int k = 1; k <= MAX_K; k++) {
        cmp_count = 0;
        int a = sequential_search(search_list[k - 1], 0);
        seq_total += cmp_count;

        cmp_count = 0;
        int b = binary_search(search_list[k - 1], 0);
        bin_total += cmp_count;

        if (a != b) mismatch++;
        if (cross_k == -1 && bin_total < seq_total) cross_k = k;

        if (ci < check_n && k == check_k[ci]) {
            printf("%-8d %-15lld %-15lld\n", k, seq_total, bin_total);
            ci++;
        }
    }

    printf("\nNumber of result mismatches: %d\n", mismatch);
    printf("First K where Quick + Binary beats Sequential: %d\n", cross_k);

    return 0;
}