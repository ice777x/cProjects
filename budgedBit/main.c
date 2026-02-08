#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 1000
#define FILENAME "budget.csv"

typedef struct {
  int id;
  char date[12];
  char description[100];
  double amount;
} Transaction;

Transaction transactions[MAX_TRANSACTIONS];
int transaction_count = 0;

// Function Prototypes
void load_transactions();
void save_transactions();
void add_transaction();
void list_transactions();
void delete_transaction();
void print_balance();
void clear_input_buffer();

int main(void) {
  load_transactions();

  int choice;
  while (true) {
    printf("\n============================\n");
    printf("   BudgetBit - Expense Tracker\n");
    printf("============================\n");
    printf("1. Add Transaction\n");
    printf("2. List Transactions\n");
    printf("3. Delete Transaction\n");
    printf("4. View Balance\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1) {
      clear_input_buffer();
      continue;
    }
    clear_input_buffer();

    switch (choice) {
    case 1:
      add_transaction();
      save_transactions(); // Auto-save
      break;
    case 2:
      list_transactions();
      break;
    case 3:
      delete_transaction();
      save_transactions(); // Auto-save
      break;
    case 4:
      print_balance();
      break;
    case 5:
      printf("Goodbye!\n");
      return 0;
    default:
      printf("Invalid choice. Please try again.\n");
    }
  }
  return 0;
}

void clear_input_buffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

void load_transactions() {
  FILE *file = fopen(FILENAME, "r");
  if (!file)
    return;

  transaction_count = 0;
  while (fscanf(file, "%d,%11[^,],%99[^,],%lf\n",
                &transactions[transaction_count].id,
                transactions[transaction_count].date,
                transactions[transaction_count].description,
                &transactions[transaction_count].amount) == 4) {
    transaction_count++;
    if (transaction_count >= MAX_TRANSACTIONS)
      break;
  }
  fclose(file);
}

void save_transactions() {
  FILE *file = fopen(FILENAME, "w");
  if (!file) {
    printf("Error: Could not save data.\n");
    return;
  }

  for (int i = 0; i < transaction_count; i++) {
    fprintf(file, "%d,%s,%s,%.2f\n", transactions[i].id, transactions[i].date,
            transactions[i].description, transactions[i].amount);
  }
  fclose(file);
}

void add_transaction() {
  if (transaction_count >= MAX_TRANSACTIONS) {
    printf("Error: Transaction limit reached.\n");
    return;
  }

  Transaction t;
  // Simple auto-increment ID based on count (for simplicity in this v1)
  // A more robust ID generation logic could be used in v2
  t.id =
      (transaction_count > 0) ? transactions[transaction_count - 1].id + 1 : 1;

  printf("Enter Date (YYYY-MM-DD): ");
  if (scanf("%11s", t.date) != 1)
    return;
  clear_input_buffer();

  printf("Enter Description: ");
  if (scanf("%99[^\n]", t.description) != 1)
    return;
  clear_input_buffer();

  printf("Enter Amount (Negative for expense, Positive for income): ");
  if (scanf("%lf", &t.amount) != 1)
    return;
  clear_input_buffer();

  transactions[transaction_count++] = t;
  printf("Transaction added successfully!\n");
}

void list_transactions() {
  printf("\nID | Date       | Description          | Amount\n");
  printf("---|------------|----------------------|---------\n");
  for (int i = 0; i < transaction_count; i++) {
    printf("%-3d| %-10s | %-20s | %8.2f\n", transactions[i].id,
           transactions[i].date, transactions[i].description,
           transactions[i].amount);
  }
  printf("\n");
}

void delete_transaction() {
  int id;
  printf("Enter ID to delete: ");
  if (scanf("%d", &id) != 1) {
    clear_input_buffer();
    return;
  }
  clear_input_buffer();

  int found = -1;
  for (int i = 0; i < transaction_count; i++) {
    if (transactions[i].id == id) {
      found = i;
      break;
    }
  }

  if (found != -1) {
    // Shift remaining transactions
    for (int i = found; i < transaction_count - 1; i++) {
      transactions[i] = transactions[i + 1];
    }
    transaction_count--;
    printf("Transaction deleted.\n");
  } else {
    printf("Transaction not found.\n");
  }
}

void print_balance() {
  double total_income = 0;
  double total_expense = 0;

  for (int i = 0; i < transaction_count; i++) {
    if (transactions[i].amount > 0) {
      total_income += transactions[i].amount;
    } else {
      total_expense += transactions[i].amount;
    }
  }

  printf("\n--- Summary ---\n");
  printf("Total Income:  %10.2f\n", total_income);
  printf("Total Expense: %10.2f\n", total_expense);
  printf("Net Balance:   %10.2f\n", total_income + total_expense);
  printf("----------------\n");
}
