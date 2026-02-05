#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE 2048
#define MAX_STUDENTS 100
#define MAX_FIELD 256
#define MAX_BUFFER 50000

typedef struct {
    char name[MAX_FIELD];
    char pid[MAX_FIELD];
    char email[MAX_FIELD];
    char phone[MAX_FIELD];
    char department[MAX_FIELD];
    char year[MAX_FIELD];
} Student;

void trim(char *str);
bool is_noise_word(const char *word);
bool is_valid_name(const char *name);
bool is_valid_pid(const char *pid);
bool is_valid_email(const char *email);
bool is_valid_phone(const char *phone);
bool is_separator_line(const char *token);
bool is_year_keyword(const char *word);
void extract_students(FILE *fp, Student students[], int *count);
void print_csv(Student students[], int count);

int main(int argc, char *argv[]) {
    FILE *fp;
    
    if (argc > 1) {
        fp = fopen(argv[1], "r");
    } else {
        fp = fopen("Testing/Testcases/input1.txt", "r");
    }
    
    if (!fp) {
        fprintf(stderr, "Error opening file.\n");
        return 1;
    }
    
    Student students[MAX_STUDENTS];
    int count = 0;
    
    extract_students(fp, students, &count);
    fclose(fp);
    
    print_csv(students, count);
    
    return 0;
}

void trim(char *str) {
    if (!str || *str == '\0') return;
    
    char *start = str;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }
    
    char *end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) {
        end--;
    }
    *(end + 1) = '\0';
    
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

bool is_separator_line(const char *token) {
    if (!token || strlen(token) == 0) return false;
    
    int len = strlen(token);
    if (len < 3) return false;
    
    char first = token[0];
    if (first == '=' || first == '-' || first == '*' || first == '_') {
        for (int i = 1; i < len; i++) {
            if (token[i] != first) return false;
        }
        return true;
    }
    return false;
}

bool is_year_keyword(const char *word) {
    if (!word) return false;
    
    const char *years[] = {
        "Freshman", "Sophomore", "Junior", "Senior", "Graduate", NULL
    };
    
    for (int i = 0; years[i] != NULL; i++) {
        if (strlen(word) == strlen(years[i])) {
            bool match = true;
            for (size_t j = 0; j < strlen(word); j++) {
                if (tolower((unsigned char)word[j]) != tolower((unsigned char)years[i][j])) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
    }
    return false;
}

bool is_noise_word(const char *word) {
    if (!word || strlen(word) == 0) return true;
    
    const char *noise[] = {
        "xaxsaxa", "garbage", "noise", "xxx", "zzz", "test",
        "qwerty", "abcdef", "sdadasd", "random", "extra", 
        "text", "here", "stuff", "STUDENT", "RECORDS", NULL
    };
    
    for (int i = 0; noise[i] != NULL; i++) {
        if (strlen(word) == strlen(noise[i]) && strcmp(word, noise[i]) == 0) {
            return true;
        }
        if (strstr(word, noise[i]) != NULL) {
            return true;
        }
    }
    
    if (is_separator_line(word)) return true;
    
    if (strlen(word) <= 3) {
        bool all_digits = true;
        for (size_t i = 0; i < strlen(word); i++) {
            if (!isdigit((unsigned char)word[i])) {
                all_digits = false;
                break;
            }
        }
        if (all_digits) return true;
    }
    
    return false;
}

bool is_valid_name(const char *name) {
    if (!name || strlen(name) == 0) return false;
    
    char copy[MAX_FIELD];
    strncpy(copy, name, MAX_FIELD - 1);
    copy[MAX_FIELD - 1] = '\0';
    
    int word_count = 0;
    char *token = strtok(copy, " \t");
    
    while (token) {
        word_count++;
        if (word_count > 2) return false;
        
        if (is_noise_word(token)) return false;
        if (is_year_keyword(token)) return false;
        
        for (size_t i = 0; i < strlen(token); i++) {
            if (!isalpha((unsigned char)token[i])) {
                return false;
            }
        }
        token = strtok(NULL, " \t");
    }
    
    return word_count == 2;
}

bool is_valid_pid(const char *pid) {
    if (!pid || strlen(pid) != 8) return false;
    if (strncmp(pid, "FIU", 3) != 0) return false;
    
    for (int i = 3; i < 8; i++) {
        if (!isdigit((unsigned char)pid[i])) {
            return false;
        }
    }
    return true;
}

bool is_valid_email(const char *email) {
    if (!email || strlen(email) == 0) return false;
    
    const char *at = strchr(email, '@');
    if (!at) return false;
    
    if (strchr(at + 1, '@')) return false;
    
    return true;
}

bool is_valid_phone(const char *phone) {
    if (!phone) return false;
    
    int digit_count = 0;
    for (size_t i = 0; i < strlen(phone); i++) {
        if (isdigit((unsigned char)phone[i])) {
            digit_count++;
        }
    }
    
    return digit_count == 10;
}

void extract_students(FILE *fp, Student students[], int *count) {
    char buffer[MAX_BUFFER];
    char line[MAX_LINE];
    buffer[0] = '\0';
    
    while (fgets(line, sizeof(line), fp)) {
        strcat(buffer, line);
        strcat(buffer, " ");
    }
    
    char *tokens[2000];
    int token_count = 0;
    
    char *token = strtok(buffer, " \t\n\r");
    while (token && token_count < 2000) {
        if (strlen(token) > 0 && !is_separator_line(token)) {
            tokens[token_count++] = strdup(token);
        }
        token = strtok(NULL, " \t\n\r");
    }
    
    *count = 0;
    
    for (int i = 0; i < token_count && *count < MAX_STUDENTS; i++) {
        Student s;
        memset(&s, 0, sizeof(Student));
        
        if (i < token_count - 1) {
            char temp_name[MAX_FIELD];
            snprintf(temp_name, sizeof(temp_name), "%s %s", tokens[i], tokens[i+1]);
            
            if (is_valid_name(temp_name)) {
                strcpy(s.name, temp_name);
                
                bool found_pid = false, found_email = false;
                bool found_phone = false, found_dept = false, found_year = false;
                
                for (int j = i + 2; j < token_count && j < i + 150; j++) {
                    if (is_noise_word(tokens[j])) continue;
                    
                    if (!found_pid && is_valid_pid(tokens[j])) {
                        strcpy(s.pid, tokens[j]);
                        found_pid = true;
                    } else if (!found_email && is_valid_email(tokens[j])) {
                        strcpy(s.email, tokens[j]);
                        found_email = true;
                    } else if (!found_phone && is_valid_phone(tokens[j])) {
                        int k = 0;
                        for (size_t m = 0; m < strlen(tokens[j]); m++) {
                            if (isdigit((unsigned char)tokens[j][m])) {
                                s.phone[k++] = tokens[j][m];
                            }
                        }
                        s.phone[k] = '\0';
                        found_phone = true;
                    } else if (!found_year && is_year_keyword(tokens[j])) {
                        strcpy(s.year, tokens[j]);
                        found_year = true;
                    } else if (!found_dept && strlen(tokens[j]) > 0 && !found_year) {
                        bool valid = true;
                        for (size_t m = 0; m < strlen(tokens[j]); m++) {
                            if (!isalpha((unsigned char)tokens[j][m])) {
                                valid = false;
                                break;
                            }
                        }
                        if (valid) {
                            if (j + 1 < token_count) {
                                bool next_valid = true;
                                for (size_t m = 0; m < strlen(tokens[j+1]); m++) {
                                    if (!isalpha((unsigned char)tokens[j+1][m])) {
                                        next_valid = false;
                                        break;
                                    }
                                }
                                if (next_valid && !is_noise_word(tokens[j+1]) && !is_year_keyword(tokens[j+1])) {
                                    snprintf(s.department, sizeof(s.department), "%s %s", tokens[j], tokens[j+1]);
                                    found_dept = true;
                                    continue;
                                }
                            }
                            strcpy(s.department, tokens[j]);
                            found_dept = true;
                        }
                    }
                    
                    if (found_pid && found_email && found_phone && 
                        found_dept && found_year) {
                        break;
                    }
                }
                
                if (found_pid && found_email && found_phone && 
                    found_dept && found_year) {
                    students[*count] = s;
                    (*count)++;
                    i++;
                }
            }
        }
    }
    
    for (int i = 0; i < token_count; i++) {
        free(tokens[i]);
    }
}

void print_csv(Student students[], int count) {
    printf("Student Name,PID,Email,Phone Number,Department,Year\n");
    printf("====================================================\n");
    
    for (int i = 0; i < count; i++) {
        printf("%s,%s,%s,%s,%s,%s\n",
               students[i].name,
               students[i].pid,
               students[i].email,
               students[i].phone,
               students[i].department,
               students[i].year);
    }
}