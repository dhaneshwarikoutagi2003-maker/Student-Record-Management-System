#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student {
    int rollno;
    char name[50];
    float percentage;
    struct student *next;
};

struct student *head = NULL;

void add() {
    struct student *p = malloc(sizeof(struct student));
    if (!p) return;

    int r = 1;
    struct student *t;

    while (1) {
        int found = 0;
        for (t = head; t; t = t->next)
            if (t->rollno == r) found = 1;
        if (!found) break;
        r++;
    }

    p->rollno = r;
    printf("Enter name: ");
    scanf(" %49[^\n]", p->name);

    do {
        printf("Enter percentage: ");
        scanf("%f", &p->percentage);
    } while (p->percentage < 0 || p->percentage > 100);

    p->next = head;
    head = p;
    printf("Record added. Roll number: %d\n", r);
}

void display() {
    struct student *p = head;

    if (!p) {
        printf("No records found!\n");
        return;
    }

    printf("\nRoll No\tName\t\tPercentage\n");
    while (p) {
        printf("%d\t%-15s %.2f\n",
               p->rollno, p->name, p->percentage);
        p = p->next;
    }
}

void delete() {
    int r;
    printf("Enter roll number: ");
    scanf("%d", &r);

    struct student *p = head, *prev = NULL;

    while (p && p->rollno != r) {
        prev = p;
        p = p->next;
    }

    if (!p) {
        printf("Record not found!\n");
        return;
    }

    if (prev) prev->next = p->next;
    else head = p->next;

    free(p);
    printf("Record deleted!\n");
}

void modify() {
    int r;
    printf("Enter roll number: ");
    scanf("%d", &r);

    struct student *p = head;
    while (p && p->rollno != r)
        p = p->next;

    if (!p) {
        printf("Record not found!\n");
        return;
    }

    printf("Enter new name: ");
    scanf(" %49[^\n]", p->name);

    do {
        printf("Enter new percentage: ");
        scanf("%f", &p->percentage);
    } while (p->percentage < 0 || p->percentage > 100);

    printf("Record modified!\n");
}

void save() {
    FILE *fp = fopen("student.dat", "wb");
    struct student *p = head;

    if (!fp) return;

    while (p) {
        fwrite(p, sizeof(struct student), 1, fp);
        p = p->next;
    }

    fclose(fp);
    printf("Records saved!\n");
}

void load() {
    FILE *fp = fopen("student.dat", "rb");
    if (!fp) return;

    struct student temp, *p, *last = NULL;

    while (fread(&temp, sizeof(temp), 1, fp) == 1) {
        p = malloc(sizeof(struct student));
        if (!p) break;

        *p = temp;
        p->next = NULL;

        if (!head) head = p;
        else last->next = p;

        last = p;
    }

    fclose(fp);
}

void sort() {
    struct student *p, *q, temp;
    char ch;

    printf("n - Sort by name\np - Sort by percentage\n");
    scanf(" %c", &ch);

    for (p = head; p; p = p->next) {
        for (q = p->next; q; q = q->next) {
            int swap = 0;

            if (ch == 'n' || ch == 'N')
                swap = strcmp(p->name, q->name) > 0;
            else if (ch == 'p' || ch == 'P')
                swap = p->percentage < q->percentage;

            if (swap) {
                temp = *p;
                p->rollno = q->rollno;
                strcpy(p->name, q->name);
                p->percentage = q->percentage;

                q->rollno = temp.rollno;
                strcpy(q->name, temp.name);
                q->percentage = temp.percentage;
            }
        }
    }

    display();
}

void reverse() {
    struct student *prev = NULL, *cur = head, *next;

    while (cur) {
        next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }

    head = prev;
    printf("List reversed!\n");
}

void deleteAll() {
    struct student *p;

    while (head) {
        p = head;
        head = head->next;
        free(p);
    }

    printf("All records deleted!\n");
}

int main() {
    char ch, choice;
    load();

    do {
        printf("\n*** STUDENT RECORD MANAGEMENT ***\n");
        printf("a - Add\n");
        printf("d - Delete\n");
        printf("s - Show\n");
        printf("m - Modify\n");
        printf("v - Save\n");
        printf("t - Sort\n");
        printf("r - Reverse\n");
        printf("l - Delete all\n");
        printf("e - Exit\n");
        printf("Enter choice: ");

        scanf(" %c", &ch);

        switch (ch) {
            case 'a': case 'A': add(); break;
            case 'd': case 'D': delete(); break;
            case 's': case 'S': display(); break;
            case 'm': case 'M': modify(); break;
            case 'v': case 'V': save(); break;
            case 't': case 'T': sort(); break;
            case 'r': case 'R': reverse(); break;
            case 'l': case 'L': deleteAll(); break;

            case 'e': case 'E':
                printf("s - Save and exit\n");
                printf("e - Exit without saving\n");
                scanf(" %c", &choice);

                if (choice == 's' || choice == 'S')
                    save();

                deleteAll();
                printf("Program terminated!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (ch != 'e' && ch != 'E');

    return 0;
}
