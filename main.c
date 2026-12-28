#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

/*
this function runs all the assembler stages on one source file (given without the .as extension)
if the file was assembled successfully returns 1 else returns 0
*/
int assembleFile(char* name)
{
    FILE* ifp;
    FILE* ofp;
    Label* labelArr;
    int labelArrSize = 0;
    int flag = 1;
    int IC = 0;
    int DC = 0;
    char str[MAX_FILE_NAME];

    if(strlen(name) + strlen(".as") >= MAX_FILE_NAME)
    {
        printf("Error! file name is too long: %s\n",name);
        return 0;
    }

    sprintf(str,"%s.as",name);
    ifp = fopen(str,"r");
    if(ifp == NULL)
    {
        printf("Cannot open file %s\n",str);
        return 0;
    }

    sprintf(str,"%s.am",name);
    ofp = fopen(str,"w+");
    if(ofp == NULL)
    {
        printf("Cannot open file %s\n",str);
        fclose(ifp);
        return 0;
    }

    flag = macroHandlare(ifp,ofp);
    fclose(ifp);
    if(flag == 0)
    {
        fclose(ofp);
        return 0;
    }

    rewind(ofp);
    labelArr = createLabelTable(ofp,&labelArrSize,&IC,&DC,&flag);
    if(labelArr == NULL)
    {
        fclose(ofp);
        return 0;
    }

    if(IC + DC > IMAGE_SIZE)
    {
        printf("Error! the program is too big, %d words (maximum %d)\n",IC + DC,IMAGE_SIZE);
        flag = 0;
    }

    if(flag == 1)
    {
        rewind(ofp);
        flag = checkOperandLabels(ofp,labelArr,labelArrSize);
    }

    if(flag == 1)
    {
        rewind(ofp);
        finalPass(ofp,labelArr,labelArrSize,name);
    }
    else
    {
        printf("%s.as has errors, no output files were created\n",name);
    }

    free(labelArr);
    fclose(ofp);
    return flag;
}

int main(int argc, char* argv[])
{
    int i;
    int status = 0;

    if(argc < 2)
    {
        printf("Usage: %s file1 [file2 ...]   (file names without the .as extension)\n",argv[0]);
        return 1;
    }

    for(i = 1; i < argc; i++)
    {
        if(assembleFile(argv[i]) == 0)
            status = 1;
    }
    return status;
}
