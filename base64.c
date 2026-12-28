#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

/*
this file converts the binary code to base 64 and creates the output files
*/


/*
this function creates the output files
*/
void outPutFiles(char* name, short int* commandArr, short int* instructionArr,int firstSize,int secondSize,char* charBase,Label* labelArr,int labelArrSize)
{
    FILE* ofp;
    FILE* eofp;
    char str[MAX_FILE_NAME];
    int i;
    int first = 0;
    int firstNum = 0;
    int secondNum = 0;
    char firstChar = 'a';
    char secondChar = 'a';

    strcpy(str,name);
    strcat(str,".ob");
    ofp = fopen(str,"w");
    if(ofp == NULL)
    {
        printf("Cannot open file %s\n",str);
        return;
    }

    fprintf(ofp, "%d %d\n",firstSize,secondSize);

    for(i = 0; i < firstSize; i++)
    {
        bitAnalyze(commandArr[i],&firstNum,&secondNum);
        numToChar(firstNum,secondNum,&firstChar,&secondChar,charBase);
        fprintf(ofp, "%c %c\n",firstChar,secondChar);
    }

    for(i = 0; i < secondSize; i++)
    {
        bitAnalyze(instructionArr[i],&firstNum,&secondNum);
        numToChar(firstNum,secondNum,&firstChar,&secondChar,charBase);
        fprintf(ofp, "%c %c\n",firstChar,secondChar);
    }
    for(i = 0; i < labelArrSize; i++)
    {
        if(labelArr[i].typeFlag == 2 && first == 0)
        {
           strcpy(str,name);
           strcat(str,".ent");          
           eofp = fopen(str,"w");
           first = 1;
           if(eofp == NULL)
           {
             printf("Cannot open file %s\n",str);
             fclose(ofp);
             return;
           }
           fprintf(eofp, "%s %d\n",labelArr[i].name,labelArr[i].adress);
        }
        else if(labelArr[i].typeFlag == 2 && first == 1)
        {
           fprintf(eofp, "%s %d\n",labelArr[i].name,labelArr[i].adress);
        }  
    }
    fclose(ofp);
    if(first == 1)
       fclose(eofp);
}


/*
this function use bitwise operators to seperate the binary number to two parts so we could convert it to base 64 later
*/
void bitAnalyze(short int num,int * firstNum, int* secondNum)
{
    unsigned char mask = 63;
    *secondNum = num & mask;
    num = num >> 6;
    *firstNum = num & mask;
}
/*
this function converts the binary code to base 64
*/
void numToChar(short int firstNum,short int secondNum,char* firstChar,char* secondChar,char* charBase)
{
   int i;
   for(i = 0; i <= NUM_OF_CHARS; i++)
   {
      if(i == firstNum)
      {
         *firstChar = charBase[i];
         break;
      }
   }
   for(i = 0; i <= NUM_OF_CHARS; i++)
   {
      if(i == secondNum)
      {
         *secondChar = charBase[i];
         break;
      }
   }
}

