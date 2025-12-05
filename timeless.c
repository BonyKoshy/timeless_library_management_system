/* ==========================================================================
   PROJECT: TIMELESS LIBRARY MANAGER (v2.0)
   AUTHOR:  Bony Koshy (Asisted By Gemini AI Pro 3)
   STANDARD: ANSI C (C89)
   SYSTEMS: Turbo C, Borland, GCC, Clang, MSVC
   ========================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* --- SYSTEM ABSTRACTION LAYER ------------------------------------------ */

#if defined(__TURBOC__) || defined(__BORLANDC__)
    #define IS_TURBOC 1
    #include <conio.h>
    #include <dos.h>
    #define CLEAR_CMD clrscr()
    #define PAUSE_CMD getch()
    #define SLEEP_MS(x) delay(x)
#elif defined(_WIN32) || defined(_WIN64)
    #define IS_WINDOWS 1
    #include <conio.h>
    #include <windows.h>
    #define CLEAR_CMD system("cls")
    #define PAUSE_CMD _getch()
    #define SLEEP_MS(x) Sleep(x)
#else
    #define IS_UNIX 1
    #define CLEAR_CMD system("clear")
    #define PAUSE_CMD getchar()
    #define SLEEP_MS(x) 
#endif

/* --- CONSTANTS & FILES ------------------------------------------------- */

#define FILE_BOOKS   "BOOKS.DAT"
#define FILE_MEMBERS "MEMBERS.DAT"
#define FILE_ISSUES  "ISSUES.DAT"
#define FILE_USERS   "USERS.DAT"
#define FILE_CONFIG  "CONFIG.DAT"
#define FILE_LOG     "ACTIVITY.LOG"

#define ROLE_ADMIN   1
#define ROLE_LIB     2
#define ENC_KEY      0x5A
#define SESSION_TIMEOUT 300 

/* --- DATA STRUCTURES --------------------------------------------------- */

struct Date {
    int day, month, year;
};

struct Config {
    int fine_per_day;
    int max_issues;
    int issue_days;
};

struct User {
    char username[20];
    char password[20]; 
    int role;          
    int is_deleted;
};

struct Book {
    long id;
    char title[50];
    char author[30];
    char category[20];
    int quantity;
    int issued_count;
    int is_deleted;
};

struct Member {
    long id;
    char name[40];
    char phone[15];
    int active_issues;
    int is_deleted;
};

struct Issue {
    long id;
    long book_id;
    long member_id;
    struct Date issue_date;
    struct Date due_date;
    struct Date return_date;
    int is_returned; 
    int fine_paid;   
};

/* --- GLOBAL STATE ------------------------------------------------------ */

struct User current_user;
struct Config sys_config;
time_t last_activity;

/* --- PROTOTYPES -------------------------------------------------------- */
void log_activity(char *action, char *details);
void draw_header(char *title);
void pause_wrap();
void update_activity();
int check_session();
void get_password(char *buf, int size);
void get_string(char *buffer, int size);
long get_long();
void flush_input();

/* --- UTILITY FUNCTIONS ------------------------------------------------- */

void update_activity() {
    last_activity = time(NULL);
}

void get_date_now(struct Date *d) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    d->day = tm->tm_mday;
    d->month = tm->tm_mon + 1;
    d->year = tm->tm_year + 1900;
}

struct Date add_days(struct Date d, int days) {
    d.day += days;
    while (d.day > 30) {
        d.day -= 30;
        d.month++;
        if (d.month > 12) {
            d.month = 1;
            d.year++;
        }
    }
    return d;
}

long days_diff(struct Date start, struct Date end) {
    long s_total = (long)start.year * 360 + start.month * 30 + start.day;
    long e_total = (long)end.year * 360 + end.month * 30 + end.day;
    return e_total - s_total;
}

void encrypt_decrypt(char *str) {
    int i;
    for(i = 0; str[i] != '\0'; i++) {
        str[i] ^= ENC_KEY;
    }
}

void flush_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pause_wrap() {
    printf("\n   Press Any Key...");
    #if defined(IS_UNIX)
    flush_input(); 
    #endif
    PAUSE_CMD;
    update_activity();
}

/* --- INPUT HANDLING ---------------------------------------------------- */

void get_string(char *buffer, int size) {
    update_activity();
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            flush_input();
        }
    }
}

long get_long() {
    char buffer[20];
    get_string(buffer, 20);
    return atol(buffer);
}

void get_password(char *buf, int size) {
    int i = 0;
    char ch;
    update_activity();
    
    #if defined(IS_UNIX)
        printf("(Input hidden on Unix? No. Typing visible): ");
        get_string(buf, size);
    #else
        while(1) {
            ch = getch();
            if(ch == 13) { /* Enter */
                buf[i] = '\0';
                break;
            } else if(ch == 8) { /* Backspace */
                if(i > 0) {
                    i--;
                    printf("\b \b");
                }
            } else if(i < size - 1) {
                buf[i] = ch;
                i++;
                printf("*");
            }
        }
        printf("\n");
    #endif
}

/* --- SECURITY & SESSION ------------------------------------------------ */

int check_session() {
    if (difftime(time(NULL), last_activity) > SESSION_TIMEOUT) {
        CLEAR_CMD;
        printf("\n\n   [!] Session Timed Out. Logging out...\n");
        log_activity("AUTO_LOGOUT", "Timeout");
        SLEEP_MS(2000);
        return 0; 
    }
    return 1; 
}

int re_authenticate() {
    char pwd[20];
    update_activity();
    printf("\n   [SECURITY] Confirm Password: "); 
    get_password(pwd, 20);
    encrypt_decrypt(pwd); 
    
    if (strcmp(pwd, current_user.password) == 0) {
        return 1;
    }
    printf("   [!] Authentication Failed.\n");
    pause_wrap();
    return 0;
}

void log_activity(char *action, char *details) {
    FILE *fp = fopen(FILE_LOG, "a");
    time_t t;
    struct tm *tm;
    
    if (fp == NULL) return;
    
    t = time(NULL);
    tm = localtime(&t);
    
    fprintf(fp, "[%04d-%02d-%02d %02d:%02d] USER:%s | ACTION:%s | %s\n",
            tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday,
            tm->tm_hour, tm->tm_min,
            current_user.username, action, details);
    fclose(fp);
}

/* --- CONFIG & INIT ----------------------------------------------------- */

void load_config() {
    FILE *fp = fopen(FILE_CONFIG, "rb");
    if (fp == NULL) {
        sys_config.fine_per_day = 5;
        sys_config.max_issues = 3;
        sys_config.issue_days = 7;
        fp = fopen(FILE_CONFIG, "wb");
        if(fp) { fwrite(&sys_config, sizeof(struct Config), 1, fp); fclose(fp); }
    } else {
        fread(&sys_config, sizeof(struct Config), 1, fp);
        fclose(fp);
    }
}

void save_config() {
    FILE *fp = fopen(FILE_CONFIG, "wb");
    if(fp) {
        fwrite(&sys_config, sizeof(struct Config), 1, fp);
        fclose(fp);
        printf("\n   [SUCCESS] Configuration Saved.\n");
    }
}

void seed_admin() {
    FILE *fp = fopen(FILE_USERS, "rb");
    struct User u;
    if (fp == NULL) {
        fp = fopen(FILE_USERS, "wb");
        if(!fp) return;
        strcpy(u.username, "admin");
        strcpy(u.password, "admin123");
        encrypt_decrypt(u.password);
        u.role = ROLE_ADMIN;
        u.is_deleted = 0;
        fwrite(&u, sizeof(struct User), 1, fp);
        fclose(fp);
    } else {
        fclose(fp);
    }
}

/* --- BOOK MANAGEMENT --------------------------------------------------- */

int check_book_duplicate(long id) {
    FILE *fp = fopen(FILE_BOOKS, "rb");
    struct Book b;
    if(!fp) return 0;
    while(fread(&b, sizeof(struct Book), 1, fp)) {
        if(b.id == id) { fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}

void add_book() {
    struct Book b;
    FILE *fp;
    int loop = 1;
    
    if(current_user.role != ROLE_ADMIN) return;

    do {
        draw_header("ADD NEW BOOK");
        printf("   ID: "); b.id = get_long();
        if(check_book_duplicate(b.id)) {
            printf("   [ERROR] Book ID %ld exists.\n", b.id);
            pause_wrap(); return;
        }

        printf("   Title:    "); get_string(b.title, 50);
        printf("   Author:   "); get_string(b.author, 30);
        printf("   Category: "); get_string(b.category, 20);
        printf("   Copies:   "); b.quantity = (int)get_long();
        b.issued_count = 0;
        b.is_deleted = 0;

        fp = fopen(FILE_BOOKS, "ab");
        if(fp) {
            fwrite(&b, sizeof(struct Book), 1, fp);
            fclose(fp);
            printf("\n   [OK] Book '%s' (ID: %ld) added.\n", b.title, b.id);
            log_activity("ADD_BOOK", b.title);
        }
        
        printf("\n   1. Add Another\n   0. Back to Menu\n   Choice: ");
        if(get_long() != 1) loop = 0;
    } while(loop);
}

void view_books() {
    struct Book b;
    FILE *fp = fopen(FILE_BOOKS, "rb");
    draw_header("BOOK LIST");
    if(!fp) { printf("   No books found.\n"); pause_wrap(); return; }

    printf("   %-5s %-20s %-15s %-10s %-5s %-5s\n", "ID", "TITLE", "AUTHOR", "CATEGORY", "QTY", "ISSUED");
    printf("   --------------------------------------------------------------------\n");
    while(fread(&b, sizeof(struct Book), 1, fp)) {
        if(!b.is_deleted) {
            printf("   %-5ld %-20.20s %-15.15s %-10.10s %-5d %-5d\n", 
                   b.id, b.title, b.author, b.category, b.quantity, b.issued_count);
        }
    }
    fclose(fp);
    pause_wrap();
}

void search_book() {
    struct Book b;
    FILE *fp;
    char query[50], lower_q[50], lower_t[50];
    int found = 0, i;

    draw_header("SEARCH BOOKS");
    printf("   Keyword: "); get_string(query, 50);
    for(i=0; query[i]; i++) lower_q[i] = tolower(query[i]); lower_q[i] = 0;

    fp = fopen(FILE_BOOKS, "rb");
    if(!fp) return;

    printf("\n   %-5s %-25s %-15s %-3s\n", "ID", "TITLE", "AUTHOR", "QTY");
    printf("   -----------------------------------------------------\n");

    while(fread(&b, sizeof(struct Book), 1, fp)) {
        if(!b.is_deleted) {
            for(i=0; b.title[i]; i++) lower_t[i] = tolower(b.title[i]); lower_t[i] = 0;
            if(strstr(lower_t, lower_q)) {
                printf("   %-5ld %-25s %-15s %-3d\n", b.id, b.title, b.author, b.quantity);
                found++;
            }
        }
    }
    fclose(fp);
    printf("\n   Matches: %d\n", found);
    pause_wrap();
}

void delete_book() {
    struct Book b;
    FILE *fp;
    long id, pos;
    int found = 0;

    if(current_user.role != ROLE_ADMIN) return;
    draw_header("DELETE BOOK");
    printf("   Book ID: "); id = get_long();

    fp = fopen(FILE_BOOKS, "rb+");
    if(!fp) return;

    while(fread(&b, sizeof(struct Book), 1, fp)) {
        if(b.id == id && !b.is_deleted) {
            found = 1;
            pos = ftell(fp) - sizeof(struct Book);
            printf("   Found: '%s'.\n", b.title);
            if(re_authenticate()) {
                b.is_deleted = 1;
                fseek(fp, pos, SEEK_SET);
                fwrite(&b, sizeof(struct Book), 1, fp);
                printf("\n   [SUCCESS] Book deleted.\n");
                log_activity("DEL_BOOK", b.title);
            }
            break;
        }
    }
    fclose(fp);
    if(!found) printf("   [!] Not found.\n");
    pause_wrap();
}

/* --- MEMBER MANAGEMENT ------------------------------------------------- */

int check_member_duplicate(long id) {
    FILE *fp = fopen(FILE_MEMBERS, "rb");
    struct Member m;
    if(!fp) return 0;
    while(fread(&m, sizeof(struct Member), 1, fp)) {
        if(m.id == id) { fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}

void add_member() {
    struct Member m;
    FILE *fp;
    int loop = 1;
    
    if(current_user.role != ROLE_ADMIN) return;

    do {
        draw_header("ADD MEMBER");
        printf("   ID: "); m.id = get_long();
        if(check_member_duplicate(m.id)) { printf("   [ERROR] ID Exists.\n"); pause_wrap(); return; }

        printf("   Name:  "); get_string(m.name, 40);
        printf("   Phone: "); get_string(m.phone, 15);
        m.active_issues = 0;
        m.is_deleted = 0;

        fp = fopen(FILE_MEMBERS, "ab");
        if(fp) {
            fwrite(&m, sizeof(struct Member), 1, fp);
            fclose(fp);
            printf("\n   [OK] Member '%s' (ID: %ld) added.\n", m.name, m.id);
            log_activity("ADD_MEM", m.name);
        }
        printf("\n   1. Add Another\n   0. Back to Menu\n   Choice: ");
        if(get_long() != 1) loop = 0;
    } while(loop);
}

void view_members() {
    struct Member m;
    FILE *fp = fopen(FILE_MEMBERS, "rb");
    draw_header("MEMBER LIST");
    if(!fp) return;

    printf("   %-5s %-25s %-15s %-10s\n", "ID", "NAME", "PHONE", "ACTIVE");
    printf("   --------------------------------------------------------\n");
    while(fread(&m, sizeof(struct Member), 1, fp)) {
        if(!m.is_deleted) {
            printf("   %-5ld %-25s %-15s %-10d\n", m.id, m.name, m.phone, m.active_issues);
        }
    }
    fclose(fp);
    pause_wrap();
}

void view_member_detail() {
    struct Member m; struct Issue i; struct Book b;
    FILE *fp_m, *fp_i, *fp_b;
    long mid;
    int found_m = 0;
    char last_book[50] = "None";
    char top_category[20] = "None";
    long latest_date = 0, cur_date_val;
    char cat_list[5][20];
    int cat_count[5] = {0,0,0,0,0};
    int u_cats = 0, j;

    draw_header("MEMBER DETAILS & HISTORY");
    printf("   Enter Member ID: "); mid = get_long();

    fp_m = fopen(FILE_MEMBERS, "rb");
    if(!fp_m) return;
    while(fread(&m, sizeof(struct Member), 1, fp_m)) {
        if(m.id == mid && !m.is_deleted) {
            found_m = 1;
            printf("\n   [ PROFILE ]\n");
            printf("   Name:  %s\n", m.name);
            printf("   Phone: %s\n", m.phone);
            printf("   Active Issues: %d\n", m.active_issues);
            break;
        }
    }
    fclose(fp_m);
    if(!found_m) { printf("   [!] Member not found.\n"); pause_wrap(); return; }

    printf("\n   [ HISTORY ]\n");
    printf("   %-10s %-30s %-15s\n", "DATE", "BOOK", "STATUS");
    printf("   ----------------------------------------------------------\n");

    fp_i = fopen(FILE_ISSUES, "rb");
    if(fp_i) {
        while(fread(&i, sizeof(struct Issue), 1, fp_i)) {
            if(i.member_id == mid) {
                char b_title[50] = "Unknown", b_cat[20] = "";
                
                fp_b = fopen(FILE_BOOKS, "rb");
                if(fp_b) {
                    while(fread(&b, sizeof(struct Book), 1, fp_b)) {
                        if(b.id == i.book_id) {
                            strcpy(b_title, b.title);
                            strcpy(b_cat, b.category);
                            break;
                        }
                    }
                    fclose(fp_b);
                }

                printf("   %02d/%02d/%04d %-30.30s %-15s\n", 
                       i.issue_date.day, i.issue_date.month, i.issue_date.year,
                       b_title, i.is_returned ? "Returned" : "Borrowed");

                cur_date_val = (long)i.issue_date.year*10000 + i.issue_date.month*100 + i.issue_date.day;
                if(cur_date_val > latest_date) {
                    latest_date = cur_date_val;
                    strcpy(last_book, b_title);
                }

                if(strlen(b_cat) > 0) {
                    int known = 0;
                    for(j=0; j<u_cats; j++) {
                        if(strcmp(cat_list[j], b_cat) == 0) {
                            cat_count[j]++; known = 1; break;
                        }
                    }
                    if(!known && u_cats < 5) {
                        strcpy(cat_list[u_cats], b_cat);
                        cat_count[u_cats]++;
                        u_cats++;
                    }
                }
            }
        }
        fclose(fp_i);
    }

    if(u_cats > 0) {
        int max_c = -1, max_idx = 0;
        for(j=0; j<u_cats; j++) {
            if(cat_count[j] > max_c) { max_c = cat_count[j]; max_idx = j; }
        }
        strcpy(top_category, cat_list[max_idx]);
    }

    printf("\n   > %s last borrowed \"%s\" and mostly reads %s.\n", m.name, last_book, top_category);
    
    if(strcmp(top_category, "None") != 0) {
        printf("\n   [ SMART RECOMMENDATIONS: %s ]\n", top_category);
        fp_b = fopen(FILE_BOOKS, "rb");
        if(fp_b) {
            int shown = 0;
            while(fread(&b, sizeof(struct Book), 1, fp_b)) {
                if(!b.is_deleted && b.quantity > 0 && strcmp(b.category, top_category) == 0) {
                    printf("   * %s by %s\n", b.title, b.author);
                    shown++;
                    if(shown >= 3) break;
                }
            }
            if(shown == 0) printf("   (No new books available in this category)\n");
            fclose(fp_b);
        }
    }
    pause_wrap();
}

void delete_member() {
    struct Member m;
    FILE *fp;
    long id, pos;
    int found = 0;

    if(current_user.role != ROLE_ADMIN) return;
    draw_header("DELETE MEMBER");
    printf("   Member ID: "); id = get_long();

    fp = fopen(FILE_MEMBERS, "rb+");
    if(!fp) return;

    while(fread(&m, sizeof(struct Member), 1, fp)) {
        if(m.id == id && !m.is_deleted) {
            found = 1;
            if(m.active_issues > 0) {
                printf("   [!] Cannot delete. %d active issues.\n", m.active_issues);
            } else {
                printf("   Deleting '%s'.\n", m.name);
                if(re_authenticate()) {
                    m.is_deleted = 1;
                    pos = ftell(fp) - sizeof(struct Member);
                    fseek(fp, pos, SEEK_SET);
                    fwrite(&m, sizeof(struct Member), 1, fp);
                    printf("\n   [SUCCESS] Member deleted.\n");
                    log_activity("DEL_MEM", m.name);
                }
            }
            break;
        }
    }
    fclose(fp);
    if(!found) printf("   [!] Not found.\n");
    pause_wrap();
}

/* --- CIRCULATION ------------------------------------------------------- */

int has_book_issued(long mid, long bid) {
    FILE *fp = fopen(FILE_ISSUES, "rb");
    struct Issue i;
    if(!fp) return 0;
    while(fread(&i, sizeof(struct Issue), 1, fp)) {
        if(i.member_id == mid && i.book_id == bid && i.is_returned == 0) {
            fclose(fp); return 1;
        }
    }
    fclose(fp);
    return 0;
}

void issue_book() {
    long mid, bid, m_pos, b_pos;
    struct Book b; struct Member m; struct Issue i;
    FILE *fp_b, *fp_m, *fp_i;
    int m_found = 0, b_found = 0;

    draw_header("ISSUE BOOK");
    
    printf("   Member ID: "); mid = get_long();
    fp_m = fopen(FILE_MEMBERS, "rb+");
    if(!fp_m) return;
    while(fread(&m, sizeof(struct Member), 1, fp_m)) {
        if(m.id == mid && !m.is_deleted) {
            m_found = 1; m_pos = ftell(fp_m) - sizeof(struct Member);
            printf("   >> Member: %s (Active: %d)\n", m.name, m.active_issues);
            break;
        }
    }
    if(!m_found) { printf("   [!] Member not found.\n"); fclose(fp_m); pause_wrap(); return; }
    
    if(m.active_issues >= sys_config.max_issues) {
        printf("   [!] Limit Reached (%d).\n", sys_config.max_issues);
        fclose(fp_m); pause_wrap(); return;
    }

    printf("   Book ID:   "); bid = get_long();
    fp_b = fopen(FILE_BOOKS, "rb+");
    if(!fp_b) { fclose(fp_m); return; }
    while(fread(&b, sizeof(struct Book), 1, fp_b)) {
        if(b.id == bid && !b.is_deleted) {
            b_found = 1; b_pos = ftell(fp_b) - sizeof(struct Book);
            printf("   >> Book: %s (Stock: %d)\n", b.title, b.quantity);
            break;
        }
    }
    if(!b_found) { printf("   [!] Book not found.\n"); fclose(fp_m); fclose(fp_b); pause_wrap(); return; }
    
    if(b.quantity <= 0) {
        printf("   [!] Out of Stock.\n"); fclose(fp_m); fclose(fp_b); pause_wrap(); return;
    }

    if(has_book_issued(mid, bid)) {
        printf("   [!] This member already has this book issued!\n");
        fclose(fp_m); fclose(fp_b); pause_wrap(); return;
    }

    b.quantity--; b.issued_count++;
    fseek(fp_b, b_pos, SEEK_SET); fwrite(&b, sizeof(struct Book), 1, fp_b);

    m.active_issues++;
    fseek(fp_m, m_pos, SEEK_SET); fwrite(&m, sizeof(struct Member), 1, fp_m);

    fp_i = fopen(FILE_ISSUES, "ab");
    i.id = time(NULL); i.member_id = mid; i.book_id = bid;
    i.is_returned = 0; i.fine_paid = 0;
    i.return_date.day = 0; i.return_date.month = 0; i.return_date.year = 0;
    get_date_now(&i.issue_date);
    i.due_date = add_days(i.issue_date, sys_config.issue_days);
    fwrite(&i, sizeof(struct Issue), 1, fp_i);

    fclose(fp_b); fclose(fp_m); fclose(fp_i);
    printf("\n   [SUCCESS] Issued '%s' to '%s'.\n", b.title, m.name);
    log_activity("ISSUE", b.title);
    pause_wrap();
}

void return_book() {
    long mid, bid, i_pos;
    struct Issue i; struct Book b; struct Member m;
    FILE *fp_i, *fp_b, *fp_m;
    struct Date now;
    long days_late, fine = 0;
    int found = 0;

    draw_header("RETURN BOOK");
    printf("   Member ID: "); mid = get_long();
    printf("   Book ID:   "); bid = get_long();

    fp_i = fopen(FILE_ISSUES, "rb+");
    if(!fp_i) return;

    while(fread(&i, sizeof(struct Issue), 1, fp_i)) {
        if(i.member_id == mid && i.book_id == bid && i.is_returned == 0) {
            found = 1;
            i_pos = ftell(fp_i) - sizeof(struct Issue);
            
            get_date_now(&now);
            days_late = days_diff(i.due_date, now);
            
            if(days_late > 0) {
                fine = days_late * sys_config.fine_per_day;
                printf("\n   [ALERT] Late Days: %ld | Fine: $%ld\n", days_late, fine);
                printf("   Mark fine as paid now? (y/n): ");
                if(getchar() == 'y') i.fine_paid = 1; else i.fine_paid = 0;
                flush_input();
            } else {
                printf("\n   [OK] No fine. Returned on time.\n");
                i.fine_paid = 1; 
            }

            i.is_returned = 1; i.return_date = now;
            fseek(fp_i, i_pos, SEEK_SET);
            fwrite(&i, sizeof(struct Issue), 1, fp_i);

            fp_b = fopen(FILE_BOOKS, "rb+");
            while(fread(&b, sizeof(struct Book), 1, fp_b)) {
                if(b.id == bid) {
                    b.quantity++;
                    fseek(fp_b, -((long)sizeof(struct Book)), SEEK_CUR);
                    fwrite(&b, sizeof(struct Book), 1, fp_b);
                    break;
                }
            }
            fclose(fp_b);

            fp_m = fopen(FILE_MEMBERS, "rb+");
            while(fread(&m, sizeof(struct Member), 1, fp_m)) {
                if(m.id == mid) {
                    m.active_issues--;
                    fseek(fp_m, -((long)sizeof(struct Member)), SEEK_CUR);
                    fwrite(&m, sizeof(struct Member), 1, fp_m);
                    break;
                }
            }
            fclose(fp_m);
            printf("\n   [SUCCESS] Return processed.\n");
            log_activity("RETURN", "OK");
            break;
        }
    }
    fclose(fp_i);
    if(!found) printf("   [!] No active issue found.\n");
    pause_wrap();
}

void report_overdue() {
    FILE *fp_i, *fp_b, *fp_m;
    struct Issue i; struct Book b; struct Member m;
    struct Date now;
    long diff, fine;
    int count = 0;

    draw_header("OVERDUE REPORT");
    get_date_now(&now);
    
    fp_i = fopen(FILE_ISSUES, "rb");
    if(!fp_i) return;

    printf("   %-15s %-20s %-10s %-5s %-5s\n", "MEMBER", "BOOK", "DUE DATE", "DAYS", "FINE");
    printf("   --------------------------------------------------------------\n");

    while(fread(&i, sizeof(struct Issue), 1, fp_i)) {
        if(i.is_returned == 0) {
            diff = days_diff(i.due_date, now);
            if(diff > 0) {
                fine = diff * sys_config.fine_per_day;
                char b_title[50] = "Unknown", m_name[40] = "Unknown";
                
                fp_b = fopen(FILE_BOOKS, "rb");
                if(fp_b) {
                    while(fread(&b, sizeof(struct Book), 1, fp_b)) 
                        if(b.id == i.book_id) { strcpy(b_title, b.title); break; }
                    fclose(fp_b);
                }
                
                fp_m = fopen(FILE_MEMBERS, "rb");
                if(fp_m) {
                    while(fread(&m, sizeof(struct Member), 1, fp_m)) 
                        if(m.id == i.member_id) { strcpy(m_name, m.name); break; }
                    fclose(fp_m);
                }

                printf("   %-15.15s %-20.20s %02d/%02d/%04d %-5ld $%ld\n", 
                       m_name, b_title, i.due_date.day, i.due_date.month, i.due_date.year, diff, fine);
                count++;
            }
        }
    }
    fclose(fp_i);
    printf("\n   Total Overdue: %d\n", count);
    pause_wrap();
}

/* --- ADMIN & USERS ----------------------------------------------------- */

void manage_users() {
    struct User u;
    FILE *fp;
    draw_header("USER MANAGEMENT");
    if(current_user.role != ROLE_ADMIN) return;

    printf("   1. Add User\n   2. View Users\n   Choice: ");
    if(get_long() == 1) {
        if(!re_authenticate()) return;
        printf("   Username: "); get_string(u.username, 20);
        printf("   Password: "); get_password(u.password, 20);
        printf("   Role (1=Admin, 2=Lib): "); u.role = (int)get_long();
        u.is_deleted = 0;
        encrypt_decrypt(u.password);
        fp = fopen(FILE_USERS, "ab");
        fwrite(&u, sizeof(struct User), 1, fp);
        fclose(fp);
        printf("\n   [OK] User '%s' added.\n", u.username);
    } else {
        fp = fopen(FILE_USERS, "rb");
        printf("\n   %-15s %-10s\n", "USERNAME", "ROLE");
        while(fread(&u, sizeof(struct User), 1, fp)) {
            if(!u.is_deleted) printf("   %-15s %-10s\n", u.username, u.role==1?"ADMIN":"LIBRARIAN");
        }
        fclose(fp);
    }
    pause_wrap();
}

void edit_config() {
    draw_header("GLOBAL CONFIG");
    if(current_user.role != ROLE_ADMIN) return;
    if(!re_authenticate()) return;
    
    printf("   1. Fine/Day ($%d)\n   2. Max Issues (%d)\n   3. Issue Days (%d)\n   Item: ", 
           sys_config.fine_per_day, sys_config.max_issues, sys_config.issue_days);
    switch(get_long()) {
        case 1: printf("   New Fine: "); sys_config.fine_per_day = (int)get_long(); break;
        case 2: printf("   New Max: "); sys_config.max_issues = (int)get_long(); break;
        case 3: printf("   New Days: "); sys_config.issue_days = (int)get_long(); break;
    }
    save_config();
}

void change_password() {
    struct User u;
    FILE *fp;
    char old_pass[20], new_pass[20], confirm[20];
    long pos;
    int found = 0;

    draw_header("CHANGE PASSWORD");
    while(1) {
        printf("   Old Password: "); get_password(old_pass, 20);
        encrypt_decrypt(old_pass);
        if(strcmp(old_pass, current_user.password) == 0) break;
        printf("   [!] Incorrect. Press 'x' to cancel or Any Key to retry.\n");
        if(PAUSE_CMD == 'x') return;
    }

    printf("   New Password: "); get_password(new_pass, 20);
    printf("   Confirm Pass: "); get_password(confirm, 20);
    
    if(strcmp(new_pass, confirm) != 0 || strlen(new_pass) == 0) {
        printf("   [!] Mismatch or empty.\n"); pause_wrap(); return;
    }

    fp = fopen(FILE_USERS, "rb+");
    while(fread(&u, sizeof(struct User), 1, fp)) {
        if(strcmp(u.username, current_user.username) == 0 && !u.is_deleted) {
            pos = ftell(fp) - sizeof(struct User);
            strcpy(u.password, new_pass);
            encrypt_decrypt(u.password);
            fseek(fp, pos, SEEK_SET);
            fwrite(&u, sizeof(struct User), 1, fp);
            strcpy(current_user.password, u.password); 
            printf("\n   [SUCCESS] Password changed.\n");
            found = 1;
            break;
        }
    }
    fclose(fp);
    pause_wrap();
}

/* --- SYSTEM CORE ------------------------------------------------------- */

int login() {
    FILE *fp;
    struct User u;
    char in_user[20], in_pass[20];
    
    seed_admin();

    while (1) {
        CLEAR_CMD;
        printf("\n   === TIMELESS LIBRARY PRO (v2.2) ===\n");
        printf("   Username (0 to Exit): "); get_string(in_user, 20);
        
        if(strcmp(in_user, "0") == 0) return 0;

        printf("   Password: "); get_password(in_pass, 20);

        fp = fopen(FILE_USERS, "rb");
        if (fp != NULL) {
            while (fread(&u, sizeof(struct User), 1, fp) == 1) {
                if (!u.is_deleted) {
                    encrypt_decrypt(u.password); 
                    if (strcmp(u.username, in_user) == 0 && strcmp(u.password, in_pass) == 0) {
                        encrypt_decrypt(u.password); 
                        current_user = u;
                        update_activity();
                        fclose(fp);
                        return 1;
                    }
                }
            }
            fclose(fp);
        }
        printf("\n   [!] Invalid Login. Try again.\n");
        SLEEP_MS(1000);
    }
}

void dashboard() {
    long books=0, members=0, issues=0, overdue=0;
    struct Book b; struct Member m; struct Issue i; struct Date now;
    FILE *fp;
    get_date_now(&now);

    fp = fopen(FILE_BOOKS, "rb"); if(fp){ while(fread(&b, sizeof(b),1,fp)) if(!b.is_deleted) books++; fclose(fp); }
    fp = fopen(FILE_MEMBERS, "rb"); if(fp){ while(fread(&m, sizeof(m),1,fp)) if(!m.is_deleted) members++; fclose(fp); }
    fp = fopen(FILE_ISSUES, "rb"); if(fp){ 
        while(fread(&i, sizeof(i),1,fp)) {
            if(!i.is_returned) {
                issues++;
                if(days_diff(i.due_date, now) > 0) overdue++;
            }
        } fclose(fp); 
    }

    draw_header("DASHBOARD");
    printf("   Books: %ld  |  Members: %ld\n", books, members);
    printf("   Active Issues: %ld  |  Overdue: %ld\n\n", issues, overdue);
}

void draw_header(char *title) {
    CLEAR_CMD;
    printf("\n  ======================================================\n");
    printf("   TIMELESS LIBRARY v2.0 | User: %s | Role: %s\n", 
           current_user.username, current_user.role==1?"Admin":"Lib");
    printf("  ======================================================\n");
    printf("   >> %s \n", title);
    printf("  ------------------------------------------------------\n");
}

/* --- MAIN LOOPS -------------------------------------------------------- */

int main() {
    long choice;
    load_config();

    while(1) { 
        if(login()) {
            while(1) { 
                if(!check_session()) break; 
                
                dashboard();
                printf("   1. Book Management\n");
                printf("   2. Member Management\n");
                printf("   3. Circulation\n");
                if(current_user.role == ROLE_ADMIN) printf("   4. Admin & Reports\n");
                else printf("   4. Reports\n");
                printf("   5. Logout\n");
                printf("   Choice: ");
                
                choice = get_long();

                if(choice == 1) {
                    int loop = 1;
                    while(loop) {
                        draw_header("BOOK MENU");
                        printf("   1. Add (Admin)\n   2. View\n   3. Search\n   4. Delete (Admin)\n   0. Back\n   > ");
                        switch(get_long()) {
                            case 1: add_book(); break;
                            case 2: view_books(); break;
                            case 3: search_book(); break;
                            case 4: delete_book(); break; 
                            case 0: loop = 0; break;
                        }
                    }
                }
                else if(choice == 2) {
                    int loop = 1;
                    while(loop) {
                        draw_header("MEMBER MENU");
                        printf("   1. Add (Admin)\n   2. View List\n   3. Member Detail/History\n   4. Delete (Admin)\n   0. Back\n   > ");
                        switch(get_long()) {
                            case 1: add_member(); break;
                            case 2: view_members(); break;
                            case 3: view_member_detail(); break;
                            case 4: delete_member(); break;
                            case 0: loop = 0; break;
                        }
                    }
                }
                else if(choice == 3) {
                    draw_header("CIRCULATION");
                    printf("   1. Issue Book\n   2. Return Book\n   0. Back\n   Choice: ");
                    choice = get_long();
                    if(choice == 1) issue_book(); 
                    if(choice == 2) return_book();
                }
                else if(choice == 4) {
                    draw_header("REPORTS & ADMIN");
                    if(current_user.role == ROLE_ADMIN) {
                         printf("   1. Overdue Report\n   2. User Manager\n   3. Config\n   4. Change Password\n   0. Back\n   > ");
                         switch(get_long()) {
                             case 1: report_overdue(); break;
                             case 2: manage_users(); break;
                             case 3: edit_config(); break;
                             case 4: change_password(); break;
                         }
                    } else {
                         printf("   1. Overdue Report\n   2. Change Password\n   0. Back\n   > ");
                         switch(get_long()) {
                             case 1: report_overdue(); break;
                             case 2: change_password(); break;
                         }
                    }
                }
                else if(choice == 5) {
                    printf("\n   Confirm Logout? (y/n): ");
                    if(getchar() == 'y') {
                        flush_input(); 
                        log_activity("LOGOUT", "User Action");
                        break; 
                    }
                    flush_input();
                }
            }
        } else {
            break; 
        }
    }
    return 0;
}