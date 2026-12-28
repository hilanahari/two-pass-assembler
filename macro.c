#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "header.h"
/*
in this file we spread the macro
*/

/*
this function checks if the line is empty
*/
int is_empty_line(const char* line) {
    while (*line) {
        if (!isspace((unsigned char)*line)) {
            return 0;
        }
        line++;
    }
    return 1;
}

/*
this function removes the end of line characters from the end of the string
*/
void removeNewLine(char* str)
{
    str[strcspn(str,"\r\n")] = '\0';
}

/*
this function creates an empty macro which his name it recives as input and returns it
*/
macro createNewMacro(char* str)
{
    macro s1;
    strcpy(s1.name,str);
    s1.usedSize = 0;
    s1.size = 1;
    s1.content = (char*)malloc(s1.size * sizeof(char));
    if(s1.content == NULL)
        printf("memory allocation failed\n");
    else
        s1.content[0] = '\0';
    return s1;
}

/*
this function adds a line to the end of the macro content, returns 1 if it succeeded else returns 0
*/
int addLineToMacro(macro* m, char* line)
{
    int len = strlen(line);
    int needed = m->usedSize + len + 2; /* the line, '\n' and '\0' */
    char* temp;
    if(needed > m->size)
    {
        temp = (char*)realloc(m->content,needed * sizeof(char));
        if(temp == NULL)
        {
            printf("memory allocation failed\n");
            return 0;
        }
        m->content = temp;
        m->size = needed;
    }
    strcpy(m->content + m->usedSize,line);
    strcat(m->content + m->usedSize,"\n");
    m->usedSize = m->usedSize + len + 1;
    return 1;
}

/*
this function frees the macro array and the content of each macro
*/
void freeMacros(macro* arr, int count)
{
    int i;
    for(i = 0; i < count; i++)
        free(arr[i].content);
    free(arr);
}


/*
this function responsible for the macro spread phase by going over the whole file and once it reads the token "mcro" it stores the lines that follow into an array in which later it will write to the output file as the content between "mcro" and "endmcro" it deletes comment lines and empty lines
returns 1 if the spread succeeded else returns 0
*/
int macroHandlare(FILE* ifp, FILE* ofp)
{
    char tempStr[MAX_LINE_LENGTH];
    char findMcro[MAX_LINE_LENGTH];
    int foundMacro;
    char seps[] = " \t";
    char* token;
    int i;
    int lineNum = 0;
    int usedSize = 0; /* number of macros in arr */
    int size = 1;
    int flag = 0; /* 1 while reading the lines of a macro */
    int valid = 1;
    macro* arr;
    macro* temp;
    arr = (macro*)malloc(size * sizeof(macro));
    if(arr == NULL)
    {
        printf("memory allocation failed\n");
        return 0;
    }
    while(valid == 1 && fgets(tempStr,MAX_LINE_LENGTH,ifp) != NULL)
    {
        lineNum++;
        if(strchr(tempStr,'\n') == NULL && strlen(tempStr) == MAX_LINE_LENGTH - 1)
        {
            printf("Error! line is too long, line %d of the source file\n",lineNum);
            valid = 0;
            break;
        }
        removeNewLine(tempStr);
        if(tempStr[0] == ';' || is_empty_line(tempStr))
            continue;

        strcpy(findMcro,tempStr);
        token = strtok(findMcro,seps);
        if(strcmp(token,"mcro") == 0)
        {
            token = strtok(NULL,seps);
            if(token == NULL || flag == 1)
            {
                printf("Error! invalid macro definition, line %d of the source file\n",lineNum);
                valid = 0;
                break;
            }
            if(usedSize == size)
            {
                size = size * ENLARGE_SIZE;
                temp = (macro*)realloc(arr,size * sizeof(macro));
                if(temp == NULL)
                {
                    printf("memory allocation failed\n");
                    valid = 0;
                    break;
                }
                arr = temp;
            }
            arr[usedSize] = createNewMacro(token);
            if(arr[usedSize].content == NULL)
            {
                valid = 0;
                break;
            }
            usedSize++;
            flag = 1;
        }
        else if(strcmp(token,"endmcro") == 0)
        {
            if(flag == 0)
            {
                printf("Error! endmcro without mcro, line %d of the source file\n",lineNum);
                valid = 0;
            }
            flag = 0;
        }
        else if(flag == 1)
        {
            valid = addLineToMacro(&arr[usedSize - 1],tempStr);
        }
        else
        {
            foundMacro = 0;
            for(i = 0; i < usedSize && foundMacro == 0; i++)
            {
                if(strcmp(token,arr[i].name) == 0)
                {
                    foundMacro = 1;
                    fputs(arr[i].content,ofp);
                }
            }
            if(foundMacro == 0)
                fprintf(ofp,"%s\n",tempStr);
        }
    }
    if(valid == 1 && flag == 1)
    {
        printf("Error! missing endmcro for macro %s\n",arr[usedSize - 1].name);
        valid = 0;
    }
    freeMacros(arr,usedSize);
    return valid;
}
