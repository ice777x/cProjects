# BudgetBit
#### Video Demo:  <URL HERE>
#### Description:

BudgetBit is a lightweight, command-line interface (CLI) expense tracker written in C. It allows users to manage their personal finances by tracking income and expenses efficiently without the need for complex graphical interfaces or internet connectivity.

The project was cultivated from a desire to apply low-level programming concepts learned in CS50x, specifically file manipulation, memory management, and structured data handling, to a practical, everyday tool.

## Features

-   **Add Transaction**: Users can add income (positive amounts) or expenses (negative amounts) with a date and description.
-   **List Transactions**: detailed view of all historical transactions formatted in a readable table.
-   **Delete Transaction**: functionality to remove erroneous or outdated entries by their unique ID.
-   **View Balance**: Instant calculation of total income, total expenses, and the current net balance.
-   **Data Persistence**: All data is automatically saved to `budget.csv`, ensuring that records are preserved between sessions.

## Files

-   **main.c**: This single-file source code contains the entire logic of the application. It defines the `Transaction` structure, handles the main application loop, processes user input, and manages reading from and writing to the CSV file.
-   **budget.csv**: The data storage file. It uses a simple Comma-Separated Values format to store transaction details (ID, Date, Description, Amount).
-   **Makefile**: A build script to easily compile the project using `clang` with appropriate flags for debugging and error checking.

## Design Choices

1.  **CSV for Storage**: I chose CSV because it is human-readable, portable, and easy to parse in C without heavy external libraries. This fits the "lightweight" philosophy of the tool.
2.  **Fixed-size Arrays**: To keep the implementation straightforward and robust for this scope, I used a fixed maximum number of transactions (`MAX_TRANSACTIONS`). This avoids the complexity of dynamic reallocations while still allowing for a significant amount of data (1000 entries) for personal use.
3.  **Interactive Loop**: The program runs in a `while(1)` loop, clearing the screen (using ANSI escape codes) and re-printing the menu after each action. This mimics the feel of a more complex application rather than a one-off command execution.

## How to Run

1.  Compile the program:
    ```bash
    make
    ```
2.  Run the executable:
    ```bash
    ./budgetbit
    ```
3.  Follow the on-screen menu instructions.
