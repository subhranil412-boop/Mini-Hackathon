// Monthly Expense Tracker (first year C project)
// takes a budget, stores expenses, shows category totals + budget status

#include <stdio.h>
#include <string.h>

#define MAX 100
#define CATS 7

struct expense {
    char name[50];
    int cat;        // 0 to 6, matches the index in cats[]
    float amount;
};

// category names
char cats[CATS][15] = {"Food", "Travel", "Books", "Entertainment", "Health", "Shopping", "Others"};

void showCats() {
    int i;
    for (i = 0; i < CATS; i++) {
        printf("%d. %s\n", i + 1, cats[i]);
    }
}

void addExpense(struct expense e[], int *n) {
    char again;
    int c;
    float amt;

    do {
        if (*n == MAX) {
            printf("Cant add more, list is full\n");
            return;
        }

        printf("\nWhat did you spend on? ");
        scanf(" %49[^\n]", e[*n].name);

        showCats();
        printf("Pick category number: ");
        scanf("%d", &c);
        while (c < 1 || c > CATS) {
            printf("Wrong number, try again (1-%d): ", CATS);
            scanf("%d", &c);
        }

        printf("Amount: ");
        scanf("%f", &amt);
        while (amt <= 0) {
            printf("Amount should be more than 0, try again: ");
            scanf("%f", &amt);
        }

        e[*n].cat = c - 1;
        e[*n].amount = amt;
        (*n)++;

        printf("Add another one? (y/n): ");
        scanf(" %c", &again);
    } while (again == 'y' || again == 'Y');
}

// fills catTotal and returns the total spent
float getTotals(struct expense e[], int n, float catTotal[]) {
    int i;
    float total = 0;

    for (i = 0; i < CATS; i++) {
        catTotal[i] = 0;
    }
    for (i = 0; i < n; i++) {
        catTotal[e[i].cat] += e[i].amount;
        total += e[i].amount;
    }
    return total;
}

int highest(float catTotal[]) {
    int i, max = 0;
    for (i = 1; i < CATS; i++) {
        if (catTotal[i] > catTotal[max]) {
            max = i;
        }
    }
    return max;
}

void summary(struct expense e[], int n, float budget) {
    float catTotal[CATS];
    float total = getTotals(e, n, catTotal);
    float left = budget - total;
    float percent = total / budget * 100;
    int i, top;

    if (n == 0) {
        printf("\nNo expenses yet. Budget left: %.2f\n", budget);
        return;
    }

    printf("\n===== EXPENSE SUMMARY =====\n");
    for (i = 0; i < n; i++) {
        printf("%d. %-20s %-14s %8.2f\n", i + 1, e[i].name, cats[e[i].cat], e[i].amount);
    }

    printf("\nCategory-wise totals:\n");
    for (i = 0; i < CATS; i++) {
        printf("%-14s %8.2f\n", cats[i], catTotal[i]);
    }

    top = highest(catTotal);
    printf("\nMost spent on: %s (%.2f)\n", cats[top], catTotal[top]);

    printf("\nBudget: %.2f\n", budget);
    printf("Spent: %.2f (%.1f%%)\n", total, percent);

    if (total > budget) {
        printf("Remaining: %.2f\n", left);
        printf("WARNING! You have crossed your budget by %.2f\n", -left);
    } else if (percent >= 80) {
        printf("Remaining: %.2f\n", left);
        printf("Careful, you have used more than 80%% of your budget.\n");
    } else {
        printf("Remaining: %.2f\n", left);
        printf("You are within budget.\n");
    }
}

void saveFile(struct expense e[], int n, float budget, char month[]) {
    char filename[40];
    float catTotal[CATS];
    float total = getTotals(e, n, catTotal);
    int i;
    FILE *fp;

    sprintf(filename, "%s_expenses.txt", month);
    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Could not open file\n");
        return;
    }

    fprintf(fp, "Expenses for %s\n", month);
    fprintf(fp, "Budget: %.2f\n\n", budget);
    for (i = 0; i < n; i++) {
        fprintf(fp, "%s, %s, %.2f\n", e[i].name, cats[e[i].cat], e[i].amount);
    }
    fprintf(fp, "\nTotal spent: %.2f\n", total);
    fprintf(fp, "Remaining: %.2f\n", budget - total);
    fclose(fp);

    printf("Saved in %s\n", filename);
}

int main() {
    struct expense e[MAX];
    int n = 0;
    int choice;
    float budget;
    char month[20];

    printf("Student Expense Tracker\n");
    printf("Enter month: ");
    scanf("%19s", month);

    printf("Enter your monthly budget: ");
    scanf("%f", &budget);
    while (budget <= 0) {
        printf("Budget should be more than 0, enter again: ");
        scanf("%f", &budget);
    }

    do {
        printf("\n1. Add expense\n2. Show summary\n3. Save and exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            addExpense(e, &n);
        } else if (choice == 2) {
            summary(e, n, budget);
        } else if (choice == 3) {
            summary(e, n, budget);
            saveFile(e, n, budget, month);
        } else {
            printf("Invalid choice\n");
        }
    } while (choice != 3);

    return 0;
}