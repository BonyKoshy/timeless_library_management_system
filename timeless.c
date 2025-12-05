/*
 * PROJECT: LIBRARY MANAGEMENT SYSTEM (v1.0)
 * AUTHOR:  Karuna Susan Benny
 * SOURCE:  MACFAST MCA Lab Record 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

/* Global Structures */
struct book {
    int b_id;
    char b_name[20];
    char b_auth[20];
    int b_copy;
} book;

struct member {
    int m_id;
    char m_name[20];
    char m_addr[40];
} member;

struct issue {
    int code;
    int m_id;
    int b_id;
    char i_date[11];
    char r_date[11];
    int fine;
} issue;

FILE *fp;

/* Function Prototypes */
void login();
void clearscreen();

// Book Functions
void bookFile();
void bookInsert();
void bookEdit();
void bookDelete();
void bookView();

// Member Functions
void memberFile();
void memberInsert();
void memberEdit();
void memberDelete();
void memberView();

// Issue Functions
void issueFile();
void issueInsert();
void issueEdit();
void issueDelete();
void issueView();

void clearscreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void login() {
    char passUser[10] = "user";
    char passWord[10] = "123";
    char matchPass[10];
    char matchUser[10];
    int value1, value2;

    printf("\n\n\n");
    printf("\n WELCOME TO LIBRARY MANAGEMENT SYSTEM");
    printf("\n\n==========\n\n");
    
    do {
        printf("\n\nUserName: ");
        gets(matchUser);
        printf("\nPassWord: ");
        gets(matchPass);
        
        value1 = strcmp(passWord, matchPass);
        value2 = strcmp(passUser, matchUser);
        
        if (value1 != 0 || value2 != 0) {
            printf("\nINVALID DETAILS TRY AGAIN...\n");
        } else {
            printf("\nLOGGED IN SUCCESSFULLY...\n");
        }
    } while (value1 != 0 || value2 != 0);
}

/* ================= MAIN PROGRAM ================= */
int main() {
    int exit_flag = 0, num;
    login();
    
    do {
        clearscreen();
        printf("\n\n LIBRARY MANAGEMENT SYSTEM");
        printf("\n\n==\n\n");
        printf("- MAIN MENU --\n\n");
        printf(" [1] Book \n\n");
        printf(" [2] Member\n\n");
        printf(" [3] Issue\n\n");
        printf(" [4] Exit\n\n");
        printf("-----------\n\n");
        printf(" ENTER YOUR CHOICE: ");
        scanf("%d", &num);
        getchar(); // Consume newline

        switch (num) {
            case 1: bookFile(); break;
            case 2: memberFile(); break;
            case 3: issueFile(); break;
            case 4: 
                exit_flag = 1;
                printf("\nTHANK YOU FOR USING THIS LIBRARY MANAGEMENT SYSTEM\n");
                break;
            default: printf("Invalid choice\n");
        }
    } while (!exit_flag);
    
    getch();
    return 0;
}

/* ================= BOOK FUNCTIONS ================= */
void bookFile() {
    int ch;
    do {
        clearscreen();
        printf("\n\n 1. INSERT NEW BOOK DETAILS\n\n 2. EDIT BOOK DETAILS\n\n 3. DELETE BOOK DETAILS\n\n 4. VIEW BOOK DETAILS\n\n 5. EXIT\n\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);
        getchar();
        switch (ch) {
            case 1: bookInsert(); break;
            case 2: bookEdit(); break;
            case 3: bookDelete(); break;
            case 4: bookView(); break;
            case 5: break;
            default: printf("Invalid choice\n");
        }
    } while (ch != 5);
}

void bookInsert() {
    clearscreen();
    fp = fopen("book.txt", "ab+");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    printf("\nEnter Book ID: ");
    scanf("%d", &book.b_id);
    getchar();
    printf("\nEnter Book name: ");
    fgets(book.b_name, sizeof(book.b_name), stdin);
    book.b_name[strcspn(book.b_name, "\n")] = 0;
    printf("\nEnter Author: ");
    fgets(book.b_auth, sizeof(book.b_auth), stdin);
    book.b_auth[strcspn(book.b_auth, "\n")] = 0;
    printf("\nEnter No. of Copies: ");
    scanf("%d", &book.b_copy);
    getchar();
    fwrite(&book, sizeof(book), 1, fp);
    fclose(fp);
    printf("\nBook Added Successfully\n");
    getch();
}

void bookView() {
    clearscreen();
    fp = fopen("book.txt", "r");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    printf("\nBook List:\n");
    while (fread(&book, sizeof(struct book), 1, fp) == 1) {
        printf("\nBook ID: %d\nBook Name: %s\nAuthor: %s\nNo. of Copies: %d\n", 
               book.b_id, book.b_name, book.b_auth, book.b_copy);
    }
    fclose(fp);
    getch();
}

void bookEdit() {
    clearscreen();
    int f = 0, rec;
    long int pos = 0;
    fp = fopen("book.txt", "rb+");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    printf("\nEnter the Book ID: ");
    scanf("%d", &rec);
    getchar();
    while (fread(&book, sizeof(struct book), 1, fp) == 1 && f == 0) {
        if (book.b_id == rec) {
            f = 1;
            printf("\nEnter new Book ID: ");
            scanf("%d", &book.b_id);
            getchar();
            printf("\nEnter Book name: ");
            fgets(book.b_name, sizeof(book.b_name), stdin);
            book.b_name[strcspn(book.b_name, "\n")] = 0;
            printf("\nEnter Author: ");
            fgets(book.b_auth, sizeof(book.b_auth), stdin);
            book.b_auth[strcspn(book.b_auth, "\n")] = 0;
            printf("\nEnter No. of Copies: ");
            scanf("%d", &book.b_copy);
            getchar();
            fseek(fp, pos, SEEK_SET);
            fwrite(&book, sizeof(struct book), 1, fp);
            printf("\nBook Details Updated successfully\n");
            break;
        } else {
            pos = ftell(fp);
        }
    }
    fclose(fp);
    if (f == 0) printf("\nNo item found\n");
    getch();
}

void bookDelete() {
    clearscreen();
    FILE *fp1;
    int f = 0, c = 0, rec;
    fp = fopen("book.txt", "r");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    fp1 = fopen("temp.txt", "a+");
    if (fp1 == NULL) {
        printf("\nError creating temporary file!");
        fclose(fp);
        getch();
        return;
    }
    printf("\nEnter the Book ID for deletion: ");
    scanf("%d", &rec);
    getchar();
    while (fread(&book, sizeof(struct book), 1, fp) == 1) {
        if (book.b_id != rec) {
            fwrite(&book, sizeof(book), 1, fp1);
            c++;
        } else {
            f = 1;
            printf("\nRecord deleted successfully\n");
        }
    }
    fclose(fp);
    fclose(fp1);
    remove("book.txt");
    rename("temp.txt", "book.txt");
    if (c == 0 && f == 1) remove("book.txt"); 
    getch();
}

/* ================= MEMBER FUNCTIONS ================= */
void memberFile() {
    int ch;
    do {
        clearscreen();
        printf("\n1. Insert Member\n\n2. Edit Member Details\n\n3. Delete Member Details\n\n4. View Member Details\n\n5. EXIT\n");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);
        getchar();
        switch (ch) {
            case 1: memberInsert(); break;
            case 2: memberEdit(); break;
            case 3: memberDelete(); break;
            case 4: memberView(); break;
            case 5: break;
            default: printf("\nInvalid choice\n");
        }
    } while (ch != 5);
}

void memberInsert() {
    clearscreen();
    fp = fopen("member.txt", "ab+");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    printf("\nEnter Member ID: ");
    scanf("%d", &member.m_id);
    getchar();
    printf("\nEnter Member name: ");
    fgets(member.m_name, sizeof(member.m_name), stdin);
    member.m_name[strcspn(member.m_name, "\n")] = 0;
    printf("\nEnter Member Address: ");
    fgets(member.m_addr, sizeof(member.m_addr), stdin);
    member.m_addr[strcspn(member.m_addr, "\n")] = 0;
    fwrite(&member, sizeof(member), 1, fp);
    fclose(fp);
    printf("\nMember Added Successfully\n");
    getch();
}

void memberView() {
    clearscreen();
    fp = fopen("member.txt", "r");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    printf("\nMember List:\n");
    while (fread(&member, sizeof(struct member), 1, fp) == 1) {
        printf("\nMember ID: %d\nMember Name: %s\nMember Address: %s\n", 
               member.m_id, member.m_name, member.m_addr);
    }
    fclose(fp);
    getch();
}

void memberEdit() {
    clearscreen();
    int f = 0, rec;
    fp = fopen("member.txt", "rb+");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    printf("\nEnter the Member ID: ");
    scanf("%d", &rec);
    getchar();
    while (fread(&member, sizeof(struct member), 1, fp) == 1 && f == 0) {
        if (member.m_id == rec) {
            f = 1;
            printf("\nEnter Member ID: ");
            scanf("%d", &member.m_id);
            getchar();
            printf("\nEnter Member name: ");
            fgets(member.m_name, sizeof(member.m_name), stdin);
            member.m_name[strcspn(member.m_name, "\n")] = 0;
            printf("\nEnter Member Address: ");
            fgets(member.m_addr, sizeof(member.m_addr), stdin);
            member.m_addr[strcspn(member.m_addr, "\n")] = 0;
            fseek(fp, -sizeof(member), SEEK_CUR);
            fwrite(&member, sizeof(member), 1, fp);
            printf("\nMember Details Updated successfully\n");
            break;
        }
    }
    fclose(fp);
    if (f == 0) printf("\nNo item found\n");
    getch();
}

void memberDelete() {
    clearscreen();
    FILE *fp1;
    int f = 0, c = 0, rec;
    fp = fopen("member.txt", "r");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    fp1 = fopen("temp.txt", "a+");
    if (fp1 == NULL) {
        printf("\nError creating temporary file!");
        fclose(fp);
        getch();
        return;
    }
    printf("\nEnter the Member ID for deletion: ");
    scanf("%d", &rec);
    getchar();
    while (fread(&member, sizeof(struct member), 1, fp) == 1) {
        if (member.m_id != rec) {
            fwrite(&member, sizeof(member), 1, fp1);
            c++;
        } else {
            f = 1;
            printf("\nRecord deleted successfully\n");
        }
    }
    fclose(fp);
    fclose(fp1);
    remove("member.txt");
    rename("temp.txt", "member.txt");
    if (c == 0 && f == 1) remove("member.txt");
    getch();
}

/* ================= ISSUE FUNCTIONS ================= */
void issueFile() {
    int ch;
    do {
        clearscreen();
        printf("\n1. Insert Issue\n\n2. Edit Issue Details\n\n3. Delete Issue Details\n\n4. View Issue Details\n\n5. EXIT\n");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);
        getchar();
        switch (ch) {
            case 1: issueInsert(); break;
            case 2: issueEdit(); break;
            case 3: issueDelete(); break;
            case 4: issueView(); break;
            case 5: break;
            default: printf("\nInvalid choice\n");
        }
    } while (ch != 5);
}

void issueInsert() {
    clearscreen();
    fp = fopen("issue.txt", "ab+");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    printf("\nEnter Issue Code: ");
    scanf("%d", &issue.code);
    getchar();
    printf("\nEnter Member ID: ");
    scanf("%d", &issue.m_id);
    getchar();
    printf("\nEnter Book ID: ");
    scanf("%d", &issue.b_id);
    getchar();
    printf("\nEnter Issue Date (DD/MM/YYYY): ");
    fgets(issue.i_date, sizeof(issue.i_date), stdin);
    issue.i_date[strcspn(issue.i_date, "\n")] = 0;
    
    printf("\nEnter Return Date (DD/MM/YYYY): ");
    fgets(issue.r_date, sizeof(issue.r_date), stdin);
    issue.r_date[strcspn(issue.r_date, "\n")] = 0;
    
    issue.fine = 0;
    fwrite(&issue, sizeof(issue), 1, fp);
    printf("\nIssue Record Added Successfully\n");
    fclose(fp);
    getch();
}

void issueView() {
    clearscreen();
    fp = fopen("issue.txt", "r");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    printf("\nIssue List:\n");
    while (fread(&issue, sizeof(struct issue), 1, fp) == 1) {
        printf("\nIssue Code: %d\nMember ID: %d\nBook ID: %d\nIssue Date: %s\nReturn Date: %s\nFine: %d\n",
               issue.code, issue.m_id, issue.b_id, issue.i_date, issue.r_date, issue.fine);
    }
    fclose(fp);
    getch();
}

void issueEdit() {
    clearscreen();
    int f = 0, rec;
    fp = fopen("issue.txt", "rb+");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    printf("\nEnter the Issue Code: ");
    scanf("%d", &rec);
    getchar();
    while (fread(&issue, sizeof(struct issue), 1, fp) == 1 && f == 0) {
        if (issue.code == rec) {
            f = 1;
            printf("\nEnter Issue Code: ");
            scanf("%d", &issue.code);
            getchar();
            printf("\nEnter Member ID: ");
            scanf("%d", &issue.m_id);
            getchar();
            printf("\nEnter Book ID: ");
            scanf("%d", &issue.b_id);
            getchar();
            printf("\nEnter Issue Date (DD/MM/YYYY): ");
            fgets(issue.i_date, sizeof(issue.i_date), stdin);
            issue.i_date[strcspn(issue.i_date, "\n")] = 0;
            printf("\nEnter Return Date (DD/MM/YYYY): ");
            fgets(issue.r_date, sizeof(issue.r_date), stdin);
            issue.r_date[strcspn(issue.r_date, "\n")] = 0;
            printf("\nEnter Fine: ");
            scanf("%d", &issue.fine);
            getchar();
            fseek(fp, -sizeof(issue), SEEK_CUR);
            fwrite(&issue, sizeof(issue), 1, fp);
            printf("\nIssue Details Updated successfully\n");
            break;
        }
    }
    fclose(fp);
    if (f == 0) printf("\nNo item found\n");
    getch();
}

void issueDelete() {
    clearscreen();
    FILE *fp1;
    int f = 0, c = 0, rec;
    fp = fopen("issue.txt", "r");
    if (fp == NULL) {
        printf("\nError opening file!");
        getch();
        return;
    }
    fp1 = fopen("temp.txt", "a+");
    if (fp1 == NULL) {
        printf("\nError creating temporary file!");
        fclose(fp);
        getch();
        return;
    }
    printf("\nEnter the Issue Code for deletion: ");
    scanf("%d", &rec);
    getchar();
    while (fread(&issue, sizeof(struct issue), 1, fp) == 1) {
        if (issue.code != rec) {
            fwrite(&issue, sizeof(issue), 1, fp1);
            c++;
        } else {
            f = 1;
            printf("\nRecord deleted successfully\n");
        }
    }
    fclose(fp);
    fclose(fp1);
    remove("issue.txt");
    rename("temp.txt", "issue.txt");
    if (c == 0 && f == 1) remove("issue.txt");
    getch();
}