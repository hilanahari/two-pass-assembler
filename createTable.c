#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"
/*
this file creates the label array
*/

/*
this function create a label array and insert the information about each label using other functions
*/
Label* createLabelTable(FILE* ofp ,int* size,int* IC, int* DC,int* flag)
{
    Label* arr;
    char** entryStr;
    char** tempArr;
    int check;
    int lineNum = 0;
    int i;
    int tokenLen;
    char str[MAX_LINE_LENGTH];
    char label[MAX_LINE_LENGTH];
    char tempStr[MAX_LINE_LENGTH];
    char checkStr[MAX_LINE_LENGTH];
    int usedSize = 0;
    int strUsedSize = 0;
    int strSize = 1;
    int size1 = 1;
    char seps[] = " \t,";
    char* token;
    arr = (Label*)malloc(size1 * sizeof(Label));
    if(arr == NULL)
    {
        printf("memory allocation faild\n");
        return NULL;
    }
    entryStr = (char**)malloc(strSize * sizeof(char*));
    if(entryStr == NULL)
    {
        printf("memory allocation faild\n");
        return NULL; 
    }
    while(fgets(str,MAX_LINE_LENGTH,ofp) != NULL)
    {
        lineNum++;
        removeNewLine(str);
	strcpy(checkStr,str);
	check = checkValidCommand(checkStr,lineNum);
	if(check == 0)
	   *flag = 0;
       if(check != 0)
       {
          strcpy(tempStr,str);
          token = strtok(tempStr,seps);
	  strcpy(label,token);
          tokenLen = strlen(token);
          if(token[tokenLen - 1] == ':')
          {
              token[tokenLen - 1] = '\0';
	      label[tokenLen - 1] = '\0';
              if(usedSize == size1)
              {
                  size1 = size1 * ENLARGE_SIZE;
                  arr = (Label*)realloc(arr,size1 * sizeof(Label));
                  if(arr == NULL)
                  {
                      printf("memory allocation failed\n");
                      return NULL;
                  }
              }
              token = strtok(NULL, seps);
              if(strcmp(token,".data") == 0 || strcmp(token,".string") == 0)
              {
                  arr[usedSize++] = createNewLabel(label,*DC);
                  arr[usedSize - 1].data_string = 1;
                  analyzeLine(DC,str);
              }
              else
              {
                  arr[usedSize++] = createNewLabel(label,*IC);
                  analyzeLine(IC,str);
              }
          }
          else if(strcmp(token,".extern") == 0)
          {
              token = strtok(NULL, seps);
              if(usedSize == size1)
              {
                  size1 = size1 * ENLARGE_SIZE;
                  arr = (Label*)realloc(arr,size1 * sizeof(Label));
                  if(arr == NULL)
                  {
                      printf("memory allocation failed\n");
                      return NULL;
                  }
              }	    
              arr[usedSize++] = createNewLabel(token,0);
              arr[usedSize - 1].typeFlag = 1;
          }
          else if(strcmp(token,".entry") == 0)
          {
	    
              token = strtok(NULL, seps);	    
              if(strUsedSize == strSize)
              {                
                  strSize = strSize * ENLARGE_SIZE;		
                  tempArr = (char**)realloc(entryStr,strSize * sizeof(char*));	        		
                  if(tempArr == NULL)
                  {
                      printf("memory allocation failed\n");
                      return NULL;
                  }
	          tempArr[strUsedSize] = (char*)malloc(MAX_LINE_LENGTH * sizeof(char));
	          strcpy(tempArr[strUsedSize++],token);
		  entryStr = tempArr;
              }
	      else
	      {	
                entryStr[strUsedSize] = (char*)malloc(MAX_LINE_LENGTH * sizeof(char));	
		strcpy(entryStr[strUsedSize++],token);
	      }            	    
          }
          else
          {
              if(strcmp(token,".data") == 0 || strcmp(token,".string") == 0)
              {
                  analyzeLine(DC,str);
              }
              else
              {
                  analyzeLine(IC,str);
              }
          }
       }
      }
      if(*flag == 1 && lableTableCorrection(arr,entryStr,usedSize,strUsedSize,IC) == 0)
          *flag = 0;
      for(i = 0; i < strUsedSize; i++)
          free(entryStr[i]);
      free(entryStr);
      *size = usedSize;
      return arr;
}

/*
this function anlyze the line and determaned how many lines needed to code the command to find out the correct adress for the next label
*/
void analyzeLine(int* num,char* str)
{
    int L = 0;
    char tempStr[MAX_LINE_LENGTH];
    int dataLen = 0;
    int stringLen = 0;
    char* commandWord;
    char* token;
    char seps[] = " \t,";
    char** stringList;
    int j = 0;
    int command = 0;
    stringList = (char**)malloc(MAX_LINE_LENGTH * sizeof(char*));
    strcpy(tempStr,str);
    if(stringList == NULL)
    {
        printf("memory allocation failed\n");
        return;
    }
    token = strtok(tempStr, seps);
    stringList[j++] = token;
    while((token = strtok(NULL,seps)))
    {
        if(strcmp(token,".data") == 0)
        {
            stringList[j++] = token;
            break;
        }
        stringList[j++] = token;
    }
    if(stringList[0][strlen(stringList[0])-1] == ':')
        command = 1;
    commandWord = stringList[command];
    if(strcmp(commandWord,"mov") == 0 || strcmp(commandWord,"cmp") == 0 || strcmp(commandWord,"add") == 0 || strcmp(commandWord,"sub") == 0)
    {
        analyzeFirstGroup(stringList,command,&L);
    }
    else if(strcmp(commandWord,"lea") == 0)
    {
        L = L + 3;
    }
    else if(strcmp(commandWord,"not") == 0 || strcmp(commandWord,"clr") == 0 || strcmp(commandWord,"inc") == 0 || strcmp(commandWord,"dec") == 0 || strcmp(commandWord,"jmp") == 0 || strcmp(commandWord,"bne") == 0 || strcmp(commandWord,"red") == 0 || strcmp(commandWord,"jsr") == 0 || strcmp(commandWord,"prn") == 0     )
    {
        L = L + 2;
    }
    else if(strcmp(commandWord,"rts") == 0 || strcmp(commandWord,"stop") == 0)
    {
        L = L + 1;
    }
    else if(strcmp(commandWord,".extern") == 0 || strcmp(commandWord,".entry") == 0)
    {
        L = L + 0;
    }
    else if(strcmp(commandWord,".string") == 0)
    {
        stringLen = strlen(stringList[command+1]);
        L = L + stringLen - 1;
    }
    else if(strcmp(commandWord,".data") == 0)
    {
        dataLen = checkDataParam(str);
        L = L + dataLen;
    }
    else
    {
        L = L + 0;
    }
    *num = *num + L;
    free(stringList);
}

/*
this function count the line of the first group of commands and pass the information using a pointer
*/
void analyzeFirstGroup(char** stringList,int command,int* L)
{
    if(stringList[command+1][0] == '@')
    {
        if(stringList[command+2][0] == '@')
            *L = *L + 2;
        else
            *L = *L + 3;
    }
    else
        *L = *L + 3;
}

/*
this function updates the data stored in the label arr ofter analyzing the entire file
returns 1 if every .entry label was defined in the file else returns 0
*/
int lableTableCorrection(Label* arr,char** entryStr,int usedSize, int strUsedSize,int* IC)
{
    int i;
    int j;
    int found;
    int valid = 1;
    for(i = 0; i < usedSize; i++)
    {
        if(arr[i].data_string == 1)
        {
           arr[i].adress = arr[i].adress + *IC;
        }           
    }
    for(j = 0; j < strUsedSize; j++)
    {
        found = 0;
        for(i = 0; i < usedSize; i++)
        {
            if(strcmp(arr[i].name,entryStr[j]) == 0 && arr[i].typeFlag != 1)
            {
                arr[i].typeFlag = 2;
                found = 1;
            }
        }
        if(found == 0)
        {
            printf("Error! entry label %s is not defined\n",entryStr[j]);
            valid = 0;
        }
    }
    return valid;
}

/*
this function creates a label using the name and adress inputs it recives and than returns it
*/
Label createNewLabel(char* name,int adress)
{
    Label l1;
    strcpy(l1.name,name);
    l1.adress = adress + 100;
    l1.typeFlag = 0;
    l1.data_string = 0;
    return l1;
}

/*
this function counts how many numbers there are after the .data instruction to prevent segmentaion fault
*/
int checkDataParam(char* str)
{
    int j = 0;
    char* token;
    int flag = 0;
    char seps[] = " \t,";
    for(token = strtok(str, seps); token != NULL; token = strtok(NULL,seps))
    {
        if(flag == 1)
            j++;
        if(strcmp(token,".data") == 0)
        {
            flag = 1;
        }
    }
    return j;
}
