#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

/*
this file checks if the input file is valid
*/


/*
this function respobsible for cheking the validation of the line it recives as input by using other funtions
if the input is valid returns 1 else returnrs 0 
*/
int checkValidCommand(char* s,int lineNum)
{
    char tempStr[MAX_LINE_LENGTH];
    char* token;
    char seps[] = " \t,";
    char** stringList;
    int j = 0;
    int checkIfData = 0;
    int check;
    int isLabelValid = 1;
    int check1;
    int finalCheck;
    int command = 0;
    finalCheck = 1;
    stringList = (char**)malloc(MAX_LINE_LENGTH * sizeof(char*));
    if(stringList == NULL)
    {
        printf("memory allocation failed\n");
        return 0;
    }        
    j = 0;
    command = 0;	
    strcpy(tempStr,s);
    check1 = checkCommas(tempStr,lineNum);
    token = strtok(tempStr, seps);
    if(token == NULL) /* the line has only commas, checkCommas already printed the error */
    {
        free(stringList);
        return 0;
    }
    if(strcmp(token,".data") == 0)
	checkIfData = 1;
    stringList[j++] = token;
    while(checkIfData != 1 && (token = strtok(NULL,seps)))
    {
   	if(strcmp(token,".data") == 0)
        {
            stringList[j++] = token;
            break;
        }
        stringList[j++] = token;
    }
    if(stringList[0][strlen(stringList[0])-1] == ':')
    {
        command = 1;
        isLabelValid = checkLabel(stringList[0],lineNum);
    }        				
    if(j <= command)
    {
        printf("Error! missing command after the label, line %d\n",lineNum);
        free(stringList);
        return 0;
    }
    check = checkValidParam(stringList,command,lineNum,j,s);
    if(check == 0)
    {
       finalCheck = 0;
    }
    free(stringList);
    if(finalCheck == 0 || check1 == 0 || isLabelValid == 0)
        return 0;
    else
        return 1;
}

/*
this function is used inside checkValidCommand and does the actual test to determinde if the line is valid such as checking the command name,number of parameters,check comma locations and etc
*/
int checkValidParam(char** arr,int command,int line,int j,char* str)
{
    char* commandWord = arr[command];
    char* operand;
    char* p;
    int flag = 1;
    if(strcmp(commandWord,"mov") == 0 || strcmp(commandWord,"add") == 0 || strcmp(commandWord,"sub") == 0)
    {
       checkFirstGroup(arr,line,&flag,j,command);
    }
    else if(strcmp(commandWord,"cmp") == 0)
    {
        if(j - command < 3)
        {
            printf("Error! missing parameter,  line %d\n",line);
            flag = 0;
        }
        else if(j - command > 3)
        {
            printf("Error! too many parameters,  line %d\n",line);
            flag = 0;
        }
        if(j - command > 1)
        {
            operand = arr[command+1];
            checkNumber(operand,line,&flag);
            checkRegister(operand,line,&flag);
        }
        if(j - command > 2)
        {
            operand = arr[command + 2];
            checkNumber(operand,line,&flag);
            checkRegister(operand,line,&flag);
        }
    }
    else if(strcmp(commandWord,"lea") == 0)
    {
       
        if(j - command < 3)
        {
            printf("Error! missing parameter,  line %d\n",line);
            flag = 0;
        }
        else if(j - command > 3)
        {
            printf("Error! too many parameters,  line %d\n",line);
            flag = 0;
        }

        if(j - command > 1)
        {
            operand = arr[command+1];
            strtol(operand,&p,10);
            if(*p == '\0')
            {
                printf("Error! invalid source operand, cant be a number, line %d\n",line);
                flag = 0;
            }
            if(operand[0] == '@')
            {
                printf("Error! invalid source operand, cant be a register, line %d\n",line);
                flag = 0;
            }
        }
        if(j - command > 2)
        {
            operand = arr[command + 2];
            strtol(operand,&p,10);
            if(*p == '\0')
            {
                printf("Error! invalid destenation operand cant be a number, line %d\n",line);
                flag = 0;
            }
            checkRegister(operand,line,&flag);
        }
    }
    else if(strcmp(commandWord,"not") == 0 || strcmp(commandWord,"clr") == 0 || strcmp(commandWord,"inc") == 0 || strcmp(commandWord,"dec") == 0 || strcmp(commandWord,"jmp") == 0 || strcmp(commandWord,"bne") == 0 || strcmp(commandWord,"red") == 0 || strcmp(commandWord,"jsr") == 0)
    {
       checkSecondGroup(arr,line,&flag,j,command);
    }
    else if(strcmp(commandWord,"prn") == 0)
    {
        if(j - command < 2)
        {
            printf("Error! missing parameter,  line %d\n",line);
            flag = 0;
        }
        else if(j - command > 2)
        {
            printf("Error! too many parameters,  line %d\n",line);
            flag = 0;
        }
       
        if(j - command > 1)
        {
            operand = arr[command + 1];
            checkNumber(operand,line,&flag);
            checkRegister(operand,line,&flag);
        }
    }
    else if(strcmp(commandWord,"rts") == 0 || strcmp(commandWord,"stop") == 0)
    {
        checkLastGroup(line,&flag,j,command);
    }
    else if(strcmp(commandWord,".extern") == 0 || strcmp(commandWord,".entry") == 0)
    {
       checkEntryExtern(line,&flag,j,command);
    }
    else if(strcmp(commandWord,".string") == 0)
    {
        int check;
        check = checkEntryExtern(line,&flag,j,command);
        if(check == 1)
        {
            if(arr[command + 1][0] != '"' || arr[command + 1][strlen(arr[command+1])-1] != '"')
            {
                printf("Error! string needs to be between quotation mark, line %d\n",line);
                flag = 0;
            }
        }
    }
    else if(strcmp(commandWord,".data") == 0)
    {
        checkValidData(str,&flag,line);
    }
    else
    {
        printf("Error! this command doesnt exist, line %d\n",line);
        flag = 0;
    }
    return flag;
}

/*
this function checks if the numbers that are extracted from the line are in the defined range and using a flag pointer to pass the information
*/
void checkNumber(char* operand,int line,int* flag)
{
    int num;
    char* p;
    strtol(operand,&p,10);
    if(*p == '\0')
    {
        num = atoi(operand);
        if(num < -(MAX_NUMBER) || num > MAX_NUMBER)
        {
            printf("Error! invalid number, line %d\n",line);
            *flag = 0;
        }
    }
}

/*
this function checks if the registers are in the defined range and using a flag pointer to pass the information
*/
void checkRegister(char* operand,int line,int* flag)
{
    if(operand[0] == '@')
    {
        if(strlen(operand) > 3 || operand[1] != 'r' || operand[2] < '0' || operand[2] > '7')
        {
            printf("Error! invalid register number, line %d\n",line);
            *flag = 0;
        }
    }
}

/*
this function checks the second group of commands and using a flag pointer to pass the information
*/
void checkSecondGroup(char** arr,int line, int* flag,int j, int command)
{
    char* p;
    char* operand;
    if(j - command < 2)
    {
        printf("Error! missing parameter,  line %d\n",line);
        *flag = 0;
    }
    else if(j - command > 2)
    {
        printf("Error! too many parameters,  line %d\n",line);
        *flag = 0;
    }
    if(j - command > 1)
    {
        operand = arr[command + 1];
        strtol(operand,&p,10);
        if(*p == '\0')
        {
            printf("Error! invalid destenation operand cant be a number, line %d\n",line);
            *flag = 0;
        }
        checkRegister(operand,line,flag);
    }
}

/*
this function checks the first group of commands and using a flag pointer to pass the information
*/
void checkFirstGroup(char** arr,int line,int* flag,int j,int command)
{

        char* operand;
        char* p;
        if(j - command < 3)
        {
            printf("Error! missing parameter,  line %d\n",line);
            *flag = 0;
        }
        else if(j - command > 3)
        {
            printf("Error! too many parameters,  line %d\n",line);
            *flag = 0;
        }
       
        if(j - command > 1)
        {
            operand = arr[command+1];
            checkNumber(operand,line,flag);
            checkRegister(operand,line,flag);
        }
        if(j - command > 2)
        {
            operand = arr[command + 2];
            strtol(operand,&p,10);
            if(*p == '\0')
            {
                printf("Error! invalid destenation operand cant be a number, line %d\n",line);
                *flag = 0;
            }
            checkRegister(operand,line,flag);
        }
}


/*
this function checks the last set of commands and using a flag pointer to pass the information
*/
void checkLastGroup(int line,int* flag,int j,int command)
{
      if(j - command < 1)
      {
          printf("Error! missing parameter,  line %d\n",line);
          *flag = 0;
      }
      else if(j - command > 1)
      {
          printf("Error! too many parameters,  line %d\n",line);
          *flag = 0;
      }
}

/*
this function checks the entry/extern commands and using a flag pointer to pass the information
*/
int checkEntryExtern(int line,int* flag,int j,int command)
{
   int check = 1;
   if(j - command > 2)
   {
       printf("Error! too many operands, line %d\n",line);
       *flag = 0;
       check = 0;
   }
   else if( j - command < 2)
   {
       printf("Error! too few operands, line %d\n",line);
       *flag = 0;
       check = 0;
   }
   return check;
}

/*
this function checks the validation of the posotions of the commans in the line if its not valid locations returns 0 else returns 1
*/
int checkCommas(char* str,int line)
{
    int flag;
    int len;
    int i;
    flag = 1;
    len = strlen(str);
    if(str[0] == ',' || str[len-1] == ',')
    {
        printf("Error! missplaced comma location, line %d\n",line);
        flag = 0;
    }
    for(i = 0; i < len-1; i++)
    {
        if(str[i] == ',' && str[i+1] == ',')
        {
            printf("Error! multiple commas in a row, line %d\n",line);
            flag = 0;
        }
    }
    return flag;
}


/*
this function checks the valitation of the tokens that follow the .data instruction, it check if the token is even a number and if so check if its in the defined range
*/
void checkValidData(char* str,int* flag,int line)
{
    char* token;
    int num;
    char* p;
    int flag1 = 0;
    char seps[] = " \t,";
    for(token = strtok(str, seps); token != NULL; token = strtok(NULL,seps))
    {
        if(flag1 == 1)
        {
            strtol(token,&p,10);
            if(*p == '\0')
            {
                num = atoi(token);
                if(num < -(MAX_NUMBER) || num > MAX_NUMBER)
                {
                    printf("Error! invalid number, line %d\n",line);
                    *flag = 0;
                }
            }
            else
            {
                printf("Error! this is not a number, line %d\n",line);
                *flag = 0;
            }
        }
        if(strcmp(token,".data") == 0)
        {
            flag1 = 1;
        }
  }
}

/*
this function checks if the label is valid if so returns 1 else returns 0
*/
int checkLabel(char* label,int lineNum)
{
    int len;
    int check;
    len = strlen(label);
    if(len > 31)
    {
       printf("Error, invalid label line: %d\n",lineNum);
       return 0;
    }
    if((label[0] >= 'a' && label[0] <= 'z') || (label[0] >= 'A' && label[0] <= 'Z'))
    {
       
    }
    else
    {
       printf("Error, invalid label letter line: %d\n",lineNum);
       return 0;
    }
    check = checkLabelLatters(label,len,lineNum);
    if(check == 0)
	return 0;
    else
	return 1;  
}

/*
this function is helper function thats checks the label length and content if valid returns 1 else returns 0
*/
int checkLabelLatters(char* label, int len,int lineNum)
{
   int i;
   for(i = 0; i < len-1; i++)
   {
      if((label[i] >= 'a' && label[i] <= 'z') || (label[i] >= 'A' && label[i] <= 'Z') || (label[i] >= '0' && label[i] <= '9'))
         continue;
      else
      {
          printf("Error, invalid label line: %d\n",lineNum);
          return 0;
      }
   }
   return 1;
}
