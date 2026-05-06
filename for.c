#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define EQUAL 0
#define BIGGER 1
#define LESS 2

//fields: 1- name, 2 - surname, 3 - date, 4 - number 
//way:increase -1, decrese -2


char *TimeToStr(time_t t){


}

typedef struct CPeople
{
    char *name;
    char *surname;
    time_t date;
    char *number;
    struct CPeople *prev;
    struct CPeople *next;

}CPeople;


int Compare(char *first, char *second)
{
    int i = 0;
    while(first[i] != '\0' && second[i] != '\0')
    {
        if(first[i] < second[i])
        {
            return LESS;
        }
        else if(first[i] > second[i])
        {
            return BIGGER;
        }
        i++;
    }
    
    int sizef = strlen(first);
    int sizes = strlen(second);
    
    if(sizef == sizes)
    {
        return EQUAL;
    }
    else if(sizef < sizes)
    {
        return LESS;
    }
    else
    {
        return BIGGER;
    }
}


CPeople* CreateNode()
{
    CPeople *node = (CPeople*)malloc(sizeof(CPeople));
    node->name = (char*)malloc(100);
    node->surname = (char*)malloc(100);
    node->number = (char*)malloc(20);
    node->prev = NULL;
    node->next = NULL;
    return node;
}


void Add(CPeople **head, CPeople **tail)
{
    CPeople *newNode = CreateNode();
    
    printf("Type name:\n");
    scanf("%s", newNode->name);
    printf("Type surname:\n");
    scanf("%s", newNode->surname);
    printf("Type number:\n");
    scanf("%s", newNode->number);
    printf("Type date (YYYY-MM-DD HH:MM:S):\n");
    char input[20];
    struct tm tm = {0};
    time_t timestamp;
    while (getchar() != '\n');
    fgets(input, sizeof(input), stdin);
    sscanf(input, "%d-%d-%d %d:%d:%d", 
           &tm.tm_year, &tm.tm_mon, &tm.tm_mday, 
           &tm.tm_hour, &tm.tm_min, &tm.tm_sec);
    tm.tm_year -= 1900; 
    tm.tm_mon -= 1; 
    tm.tm_isdst = -1;
    timestamp = mktime(&tm);
    newNode->date=timestamp;
    
    if(*head == NULL)
    {
        *head = newNode;
        *tail = newNode;
    }
    else
    {
        (*tail)->next = newNode;
        newNode->prev = *tail;
        *tail = newNode;
    }
}

void Delete(CPeople **head, CPeople **tail, char *name, char *surname)
{
    CPeople *current = *head;
    
    while(current != NULL)
    {
        if(Compare(current->name, name) == EQUAL && Compare(current->surname, surname) == EQUAL)
        {
            if(current->prev != NULL)
            {
                current->prev->next = current->next;
            }
            else
            {
                *head = current->next;
            }
            
            if(current->next != NULL)
            {
                current->next->prev = current->prev;
            }
            else
            {
                *tail = current->prev;
            }
            
            free(current->name);
            free(current->surname);
            free(current->number);
            free(current);
            printf("Person deleted\n");
            return;
        }
        current = current->next;
    }
    printf("Person not found\n");
}

void PrintBook(CPeople *head)
{
    if(head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    
    printf("==================================================\n");
    CPeople *current = head;
    int i = 1;
    while(current != NULL)
    {
        time_t raw = current->date;
        struct tm *info = localtime(&raw);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M:%S", info);
        printf("%d. %s %s | Phone: %s | Date: %s\n", i, current->name, current->surname, current->number,buffer);
        current = current->next;
        i++;
    }
    printf("==================================================\n");
}

void Sort(CPeople *head, int field, int way)
{
    if(head == NULL) return;
    
    int swapped;
    do
    {
        swapped = 0;
        CPeople *current = head;
        
        while(current->next != NULL)
        {
            int cmp = 0;
            
            if(field == 1)
            {
                cmp = Compare(current->name, current->next->name);
            }
            else if(field == 2)
            {
                cmp = Compare(current->surname, current->next->surname);
            }
            else if(field == 3)
            {
                if(current->date < current->next->date) cmp = LESS;
                else if(current->date > current->next->date) cmp = BIGGER;
                else cmp = EQUAL;
            }
            else if(field == 4)
            {
                int i = 0;
                long long num1 = atoll(current->number);
                long long num2 = atoll(current->next->number);
                if(num1 < num2) cmp = LESS;
                else if(num1 > num2) cmp = BIGGER;
                else cmp = EQUAL;
            }
            
            if((way == 1 && cmp == BIGGER) || (way == 2 && cmp == LESS))
            {
                char *tempName = current->name;
                char *tempSurname = current->surname;
                char *tempNumber = current->number;
                time_t tempDate = current->date;
                
                current->name = current->next->name;
                current->surname = current->next->surname;
                current->number = current->next->number;
                current->date = current->next->date;
                
                current->next->name = tempName;
                current->next->surname = tempSurname;
                current->next->number = tempNumber;
                current->next->date = tempDate;
                
                swapped = 1;
            }
            current = current->next;
        }
    } while(swapped);
}

void Save(CPeople *head, char *filename)
{
    FILE *f = fopen(filename, "w");
    if(f == NULL)
    {
        printf("Error opening file\n");
        return;
    }
    
    CPeople *current = head;
    while(current != NULL)
    {
        fprintf(f, "%s\n", current->name);
        fprintf(f, "%s\n", current->surname);
        fprintf(f, "%s\n", current->number);
        fprintf(f, "%ld\n", current->date);
        current = current->next;
    }
    fclose(f);
    printf("Book saved\n");
}

void Load(CPeople **head, CPeople **tail, char *filename, int mode)
{
    FILE *f = fopen(filename, "r");
    if(f == NULL)
    {
        printf("Error opening file\n");
        return;
    }
    
    if(mode == 1)
    {
        CPeople *current = *head;
        while(current != NULL)
        {
            CPeople *temp = current;
            current = current->next;
            free(temp->name);
            free(temp->surname);
            free(temp->number);
            free(temp);
        }
        *head = NULL;
        *tail = NULL;
    }
    
    char name[100];
    char surname[100];
    char number[20];
    time_t date;
    
    while(fscanf(f, "%s", name) == 1)
    {
        fscanf(f, "%s", surname);
        fscanf(f, "%s", number);
        fscanf(f, "%ld", &date);
        
        CPeople *newNode = CreateNode();
        strcpy(newNode->name, name);
        strcpy(newNode->surname, surname);
        strcpy(newNode->number, number);
        newNode->date = date;
        
        if(*head == NULL)
        {
            *head = newNode;
            *tail = newNode;
        }
        else
        {
            (*tail)->next = newNode;
            newNode->prev = *tail;
            *tail = newNode;
        }
    }
    fclose(f);
    printf("Book loaded\n");
}

int main()
{
    CPeople *head = NULL;
    CPeople *tail = NULL;
    int choice;
    
    while(1)
    {
        printf("==================================================\n");
        printf("Menu:\n");
        printf("1 - Load book from file\n");
        printf("2 - Save book to file\n");
        printf("3 - Sort book\n");
        printf("4 - Add person\n");
        printf("5 - Delete person\n");
        printf("6 - Print book\n");
        printf("7 - Exit\n");
        printf("==================================================\n");
        printf("Choose: ");
        scanf("%d", &choice);
        
        if(choice == 1)
        {
            char filename[100];
            printf("Enter filename: ");
            scanf("%s", filename);
            int mode;
            printf("1 - Replace, 2 - Add: ");
            scanf("%d", &mode);
            Load(&head, &tail, filename, mode);
        }
        else if(choice == 2)
        {
            char filename[100];
            printf("Enter filename: ");
            scanf("%s", filename);
            Save(head, filename);
        }
        else if(choice == 3)
        {
            int field, way;
            printf("Field (1-name, 2-surname, 3-date, 4-number): ");
            scanf("%d", &field);
            printf("Way (1-increase, 2-decrease): ");
            scanf("%d", &way);
            Sort(head, field, way);
            printf("Sorted\n");
        }
        else if(choice == 4)
        {
            Add(&head, &tail);
        }
        else if(choice == 5)
        {
            char name[100], surname[100];
            printf("Enter name: ");
            scanf("%s", name);
            printf("Enter surname: ");
            scanf("%s", surname);
            Delete(&head, &tail, name, surname);
        }
        else if(choice == 6)
        {
            PrintBook(head);
        }
        else if(choice == 7)
        {
            CPeople *current = head;
            while(current != NULL)
            {
                CPeople *temp = current;
                current = current->next;
                free(temp->name);
                free(temp->surname);
                free(temp->number);
                free(temp);
            }
            break;
        }
    }
    
    return 0;
}
