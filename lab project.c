#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// Structures
struct Book {
    int id;
    char title[150];
    char author[100];
    int year;
    struct Book* next;
};

struct IssuedBook {
    int id;
    char borrower[100];
    struct IssuedBook* next;
};

struct Order {
    int id;
    char viewerName[100];
    int viewerId;
    struct Order* next;
};

// Globals
struct Book* head = NULL;
struct IssuedBook* issuedHead = NULL;
struct Order* orderHead = NULL;

// Color function
void setTextColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Loading animation
void loadingAnimation(char* message) {
    setTextColor(11);
    printf("%s", message);
    for (int i = 0; i < 5; i++) {
        printf(".");
        fflush(stdout);
        Sleep(300);
    }
    printf("\n");
    setTextColor(15);
}

// Welcome message
void welcomeBanner() {
    setTextColor(11);
    char* msg = "\nWelcome to the Library Management System!\n";
    for (int i = 0; msg[i] != '\0'; i++) {
        printf("%c", msg[i]);
        fflush(stdout);
        Sleep(50);
    }
    loadingAnimation("Loading");
}

// Book functions
struct Book* createBook(int id, char* title, char* author, int year) {
    struct Book* newBook = (struct Book*)malloc(sizeof(struct Book));
    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->year = year;
    newBook->next = NULL;
    return newBook;
}

int isBookAlreadyIssued(int id) {
    struct IssuedBook* temp = issuedHead;
    while (temp != NULL) {
        if (temp->id == id) return 1;
        temp = temp->next;
    }
    return 0;
}

struct Book* searchBook(int id) {
    struct Book* temp = head;
    while (temp != NULL) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

void addBook() {
    int id, year;
    char title[150], author[100];

    setTextColor(11); printf("Enter book ID: ");
    setTextColor(11); scanf("%d", &id); getchar();

    if (searchBook(id) != NULL) {
        setTextColor(12);
        printf("Book with ID %d already exists.\n", id);
        setTextColor(15);
        return;
    }

    setTextColor(11); printf("Enter book title: ");
    setTextColor(11); fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = '\0';

    setTextColor(11); printf("Enter author name: ");
    setTextColor(11); fgets(author, sizeof(author), stdin);
    author[strcspn(author, "\n")] = '\0';

    setTextColor(11); printf("Enter publication year: ");
    setTextColor(11); scanf("%d", &year); getchar();

    struct Book* newBook = createBook(id, title, author, year);

    if (head == NULL) head = newBook;
    else {
        struct Book* temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newBook;
    }

    loadingAnimation("Adding book");
    setTextColor(10);
    printf("Book added successfully!\n");
    setTextColor(15);
}

void deleteBook(int id) {
    struct Book* temp = head;
    struct Book* prev = NULL;

    while (temp != NULL) {
        if (temp->id == id) {
            if (prev == NULL) head = temp->next;
            else prev->next = temp->next;
            free(temp);
            loadingAnimation("Deleting book");
            setTextColor(10);
            printf("Book deleted successfully!\n");
            setTextColor(15);
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    setTextColor(12);
    printf("Book not found!\n");
    setTextColor(15);
}

void issueBook() {
    int id;
    char borrower[100];

    setTextColor(11); printf("Enter book ID to issue: ");
    setTextColor(11); scanf("%d", &id); getchar();

    setTextColor(11); printf("Enter borrower's name: ");
    setTextColor(11); fgets(borrower, sizeof(borrower), stdin);
    borrower[strcspn(borrower, "\n")] = '\0';

    if (isBookAlreadyIssued(id)) {
        setTextColor(12);
        printf("Book is already issued to someone else.\n");
        setTextColor(15);
        return;
    }

struct Book* book = searchBook(id);
    if (book != NULL) {
        struct IssuedBook* newIssue = (struct IssuedBook*)malloc(sizeof(struct IssuedBook));
        newIssue->id = id;
        strcpy(newIssue->borrower, borrower);
        newIssue->next = NULL;

        if (issuedHead == NULL) issuedHead = newIssue;
        else {
            struct IssuedBook* temp = issuedHead;
            while (temp->next != NULL) temp = temp->next;
            temp->next = newIssue;
        }

        loadingAnimation("Issuing book");
        setTextColor(10);
        printf("Book issued successfully!\n");
        setTextColor(15);
    } else {
        setTextColor(12);
        printf("Book not found.\n");
        setTextColor(15);
    }
}

void returnBook() {
    int id;
    setTextColor(11); printf("Enter book ID to return: ");
    setTextColor(11); scanf("%d", &id);

    struct IssuedBook* temp = issuedHead;
    struct IssuedBook* prev = NULL;

    while (temp != NULL) {
        if (temp->id == id) {
            if (prev == NULL) issuedHead = temp->next;
            else prev->next = temp->next;
            loadingAnimation("Returning book");
            setTextColor(10);
            printf("Book returned successfully by %s!\n", temp->borrower);
            setTextColor(15);
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    setTextColor(12);
    printf("Book not found in issued list.\n");
    setTextColor(15);
}

void displayBooks() {
    struct Book* temp = head;
    if (temp == NULL) {
        setTextColor(12);
        printf("No books found.\n");
        setTextColor(15);
    } else {
        setTextColor(11);
        printf("\nBook ID\tTitle\t\tAuthor\t\tYear\n");
        setTextColor(15);
        while (temp != NULL) {
            printf("%d\t%-15s%-15s%d\n", temp->id, temp->title, temp->author, temp->year);
            temp = temp->next;
        }
    }
}

void displayIssuedBooks() {
    struct IssuedBook* temp = issuedHead;
    if (temp == NULL) {
        setTextColor(12);
        printf("No books issued.\n");
        setTextColor(15);
    } else {
        setTextColor(11);
        printf("\nBook ID\tBorrower\n");
        setTextColor(15);
        while (temp != NULL) {
            printf("%d\t%s\n", temp->id, temp->borrower);
            temp = temp->next;
        }
    }
}

void viewerInterface() {
    int choice;
    do {
        setTextColor(11);
        printf("\n========== Viewer Panel ==========\n");
        printf("1. View Books\n2. Order Book\n3. Exit Viewer\nEnter your choice: ");
        setTextColor(11);
        scanf("%d", &choice); getchar();

        if (choice == 1) {
            displayBooks();
        } else if (choice == 2) {
            int bookId, viewerId;
            char name[100];

            setTextColor(11); printf("Enter your ID number: ");
            setTextColor(11); scanf("%d", &viewerId); getchar();

            setTextColor(11); printf("Enter your name: ");
            setTextColor(11); fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';

            setTextColor(11); printf("Enter book ID to order: ");
            setTextColor(11); scanf("%d", &bookId); getchar();

            struct Book* book = searchBook(bookId);
            if (book != NULL) {
                struct Order* newOrder = (struct Order*)malloc(sizeof(struct Order));
                newOrder->id = bookId;
                strcpy(newOrder->viewerName, name);
                newOrder->viewerId = viewerId;
                newOrder->next = orderHead;
                orderHead = newOrder;

                loadingAnimation("Placing order");
                setTextColor(10);
                printf("Order placed successfully by %s (ID: %d)!\n", name, viewerId);
                setTextColor(15);
            } else {
                setTextColor(12);
                printf("Book not found.\n");
                setTextColor(15);
            }
        }
    } while (choice != 3);
}

void adminInterface() {
    int choice;
    do {
        setTextColor(11);
        printf("\n========== Admin Panel ==========\n");
        printf("1. Add Book\n2. Search Book\n3. Delete Book\n4. Display Books\n5. Issue Book\n6. Return Book\n7. Display Issued Books\n8. Exit Admin\nEnter your choice: ");
        setTextColor(11);
        scanf("%d", &choice); getchar();

        switch (choice) {
            case 1: addBook(); break;
            case 2: {
                int id;
                setTextColor(11); printf("Enter book ID to search: ");
                setTextColor(11); scanf("%d", &id); getchar();
                struct Book* book = searchBook(id);

                if (book != NULL) {
                    setTextColor(10);
                    printf("Book found:\nID: %d\nTitle: %s\nAuthor: %s\nYear: %d\n", book->id, book->title, book->author, book->year);
                    setTextColor(15);
                } else {
                    setTextColor(12);
                    printf("Book not found.\n");
                    setTextColor(15);
                }
                break;
            }
            case 3: {
                int id;
                setTextColor(11); printf("Enter book ID to delete: ");
                setTextColor(11); scanf("%d", &id); getchar();
                deleteBook(id);
                break;
            }
            case 4: displayBooks(); break;
            case 5: issueBook(); break;
            case 6: returnBook(); break;
            case 7: displayIssuedBooks(); break;
        }
    } while (choice != 8);
}

int main() {
    int choice;
    welcomeBanner();

    do {
        setTextColor(11);
        printf("\n================ Main Menu ================\n");
        printf("1. Admin Panel\n2. Viewer Panel\n3. Exit\nEnter your role: ");
        setTextColor(11);
        scanf("%d", &choice); getchar();

        loadingAnimation("Switching panel");

        switch (choice) {
            case 1: adminInterface(); break;
            case 2: viewerInterface(); break;
            case 3:
                setTextColor(10);
                printf("Thank you for using our Library System!\n");
                setTextColor(15);
                break;
            default:
                setTextColor(12);
                printf("Invalid choice.\n");
                setTextColor(15);
        }
    } while (choice != 3);

    return 0;
}
