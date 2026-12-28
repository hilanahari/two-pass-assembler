#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"
/*
in this file we create the binary instuction and commands array
*/




/* The function determines if the given string is an integer
   returns true if the given value is an integer, otherwise false.*/

int isInteger(char* str) {

    char* end;
    strtol(str, &end, 10);
    if (end == str || *end != '\0') {
        return false;
    }
    return true;
}

/* This function returns an integer that represents the label type of str (if it's a label)
   if the label doesn't exist it returns -1*/
   
int label_type(char *str, Label* labelArr, int labelArrSize)
{
    int i;
    for (i = 0; i < labelArrSize; i++) {
        if (strcmp(str, labelArr[i].name) == 0) {
            return labelArr[i].typeFlag;
        }
    }
    return -1;
}

/* This function returns the label address using the symbol table (labelArr)
   if the label doesn't exist it returns -1*/

int check_label(char *str,  Label* labelArr, int labelArrSize)
{
    int i;
    for (i = 0; i < labelArrSize; i++) {
        if (strcmp(str, labelArr[i].name) == 0) {
            return labelArr[i].adress;
        }
    }
    return -1;
}

/* This function returns an integer that represents the numebr of operands the given instruction is supposed to have
   if the instruction doesn't exist it returns -1*/

int check_grp(char *str){
   int i;
   char *first[5] = {"mov", "cmp", "add", "sub", "lea"};
   char *second[9] = {"not", "clr","inc", "dec", "jmp", "bne", "red", "prn", "jsr"};
   char *third[2] = {"rts", "stop"};
   
  for(i = 0; i < 5; i++){
    if(strcmp(str, first[i]) == 0)
        return 2;
  }

  for(i = 0; i < 9; i++){
    if(strcmp(str, second[i]) == 0)
        return 1;
  }

  for(i = 0; i < 2; i++){
    if(strcmp(str, third[i]) == 0)
        return 0;
  }

       return -1;
}

/* This function returns the opcode value of the given instruction
   if the instruction doesn't exist it returns -1*/
   
int check_instruct_op(char *str) {
    int i;
    int code;
    char *codes[16] = {"mov", "cmp", "add", "sub", "not", "clr", "lea", "inc", "dec", "jmp", "bne", "red", "prn", "jsr",
                       "rts", "stop"};

    for (i = 0; i < 16; i++) {
        if (strcmp(str, codes[i]) == 0) {
            code = i;
            return code;
        }
    }
    return -1;
}

/* This function returns the given operand type
1 for an integer, 3 for a label and 5 for a register.
if it's none of them (for example a label that wasn't defined) it returns -1
*/

int check_op_type(char *str, Label* labelArr, int labelArrSize) {
    int type;
   
     if(isInteger(str) == true)
    {
           type = 1;
           return type;
    }
   
   
    if (str[0] == '@'){
        type = 5;
        return type;
    }
       

    if (check_label(str, labelArr, labelArrSize) != -1){
        type = 3;
        return type;
    }
       
        else{
           return -1;
        }
       
}

/* This function creats a new binary word according to the operand and parameters it gets.*/

    short new_word(int operand_type, int src_dest, char *str, Label* labelArr, int labelArrSize){
         int num;
         char c;
         bitfield myBit;
         myBit.bit = 0;
         
         
         if(operand_type == 1)
         {
             num = atoi(str);
             myBit.bit = num << 2;
         }

         if(operand_type == 3){
            if((label_type(str, labelArr, labelArrSize) == 2) || (label_type(str, labelArr, labelArrSize) == 0))
            {
             num = 2;
             myBit.bit |= num;

             num = check_label(str, labelArr, labelArrSize);
             num = num << 2;
             myBit.bit = num | myBit.bit;

            }
           
            if(label_type(str, labelArr, labelArrSize) == 1)
            {
                myBit.bit = 1;
            }
         }


           if(operand_type == 5){
                c = str[2];
                num = c - '0';
                if(src_dest == src)
                    myBit.bit = num << 7;

                if(src_dest == des)
                    myBit.bit = num << 2;
            }
        return myBit.bit;
    }
   
   /*This function creats a new binary word in case both of the operands are registers and returns it*/
   
    short new_word_2r(char *firstR, char *secR, Label* labelArr, int labelArrSize)
    {
        bitfield pre;
        bitfield post;
        int num;
        char c;
       
        pre.bit = new_word(5, src, firstR, labelArr, labelArrSize);
       
        c = secR[2];
        num = c - '0';
       
        num = num << 2;
       
        post.bit = pre.bit | num;
       
        return post.bit;
    }


/*This function converts the given values to binary numbers at specific positions in the binary word*/

    short convertsToBits(bitfield bf, int part, int num){
        int mask;
        short preBit;
        preBit = bf.bit;

        if(part == 1){

            num = num << 2;
            bf.bit |= num;
        }

        if(part == 2)
        {
            mask = opcode_m;
            num = num << 5;
            bf.bit = mask & num;
        }
       

        if(part == 3)
        {
            mask = src_m;
            num = num << 9;
            bf.bit = mask & num;
            bf.bit |= preBit;
        }

        return bf.bit;
    }
   
 
  /* This function creats the first binary word of the given instruction and returns it. */
 
    short encode_first_word(char *opcode, char *firstOP, char *secOP, Label* labelArr, int labelArrSize)  
    {
        bitfield a;
        a.bit = 0;
       
        if(check_grp(opcode) == 2)
        {

        a.bit = convertsToBits(a, 2, check_instruct_op(opcode));

        a.bit = convertsToBits(a, 1, check_op_type(secOP, labelArr, labelArrSize));

        a.bit = convertsToBits(a, 3, check_op_type(firstOP, labelArr, labelArrSize));
        }
       
        if(check_grp(opcode) == 1)
        {
            a.bit = convertsToBits(a, 2, check_instruct_op(opcode));
            a.bit = convertsToBits(a, 1, check_op_type(secOP, labelArr, labelArrSize));
        }
       
        if(check_grp(opcode) == 0)
        {
            a.bit = convertsToBits(a, 2, check_instruct_op(opcode));
        }
       
        return a.bit;
    }
   
     
   /* This function converts a string to an integer using atoi and returns its binary represention*/
   
    short numToBits (char *str)
    {
        bitfield myBit;
        myBit.bit = 0;
       
        myBit.bit = atoi(str);
        return myBit.bit;
    }
   
   /* This function returns the given directive type.
      1 if it's .data and 2 if it's .string. otherwise 0 */

    short check_directive_type(char *str)
    {
        if(strcmp(str, ".data") == 0)
            return 1;
           
        if(strcmp(str, ".string") == 0)
            return 2;

        else
            return 0;
    }

/*This function extracts the n-th word from a given string */

  void getNthWord(char* str, int n, char* result) {
    int wordCount = 0;
    int inWord = 0;
    const char* delim = " \t\n,";

    while (*str != '\0') {
        if (!inWord) {
            str += strspn(str, delim);

            if (*str != '\0') {
                inWord = 1;
                wordCount++;
            }
        } else {
            if (wordCount == n) {
                int wordLength = strcspn(str, delim);
                strncpy(result, str, wordLength);
                result[wordLength] = '\0';
                return;
            }

            str += strcspn(str, delim);
            inWord = 0;
        }
    }
    result[0] = '\0';
}

/* This function writes the operand's name and address to the .ext file, only if the operand is an extern label.
   the file is created the first time an extern label is used */

void writeExtern(FILE** ext, char* file_name, char* operand, long address, Label* labelArr, int labelArrSize)
{
    char str[MAX_FILE_NAME];

    if(label_type(operand, labelArr, labelArrSize) != 1)
        return;

    if(*ext == NULL)
    {
        sprintf(str, "%s.ext", file_name);
        *ext = fopen(str, "w");
        if(*ext == NULL)
        {
            printf("Cannot open file %s\n", str);
            return;
        }
    }
    fprintf(*ext, "%s %ld\n", operand, address);
}

/* This function goes through the given file and checks that every label that is used as an operand
   was defined in the file or declared as extern. returns 1 if all of them were, otherwise 0 */

int checkOperandLabels(FILE* ofp, Label* labelArr, int labelArrSize)
{
    char line[MAX_LINE_LENGTH];
    char word[WORD_LEN];
    int lineNum = 0;
    int num_w;
    int operands;
    int i;
    int valid = 1;

    while(fgets(line, MAX_LINE_LENGTH, ofp) != NULL)
    {
        lineNum++;
        num_w = 1;
        getNthWord(line, 1, word);
        if(word[0] != '\0' && word[strlen(word) - 1] == ':')
        {
            num_w = 2;
            getNthWord(line, 2, word);
        }

        operands = check_grp(word);
        for(i = 1; i <= operands; i++)
        {
            getNthWord(line, num_w + i, word);
            if(word[0] != '\0' && check_op_type(word, labelArr, labelArrSize) == -1)
            {
                printf("Error! label %s is not defined, line %d\n", word, lineNum);
                valid = 0;
            }
        }
    }
    return valid;
}

/* This function goes through the given file (line by line) and converts its source code to its binary represention.*/

void finalPass(FILE* ofp, Label* labelArr, int labelArrSize, char* file_name) {
   
    char line[MAX_LINE_LENGTH];
    long ic = 0, dc = 0;
    short int data_image[IMAGE_SIZE];
    short int code_image[IMAGE_SIZE];
    char result[WORD_LEN];
    char first[WORD_LEN];  
    char second[WORD_LEN];  
    int word_l;
    char *first_w;
    char *first_op;
    char *sec_op;
    int num_w;
    int i;
    int dec_address = ADDRESS;
    FILE *ext = NULL;
    char charBase[] = {'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z','a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z','0','1','2','3','4','5','6','7','8','9','+','/'};


     while(fgets(line, MAX_LINE_LENGTH,ofp) != NULL)
        {

              getNthWord(line , 1, result);
              first_w = result;
              word_l = strlen(first_w);
              num_w = 1;
             
              if(first_w[word_l -1] == ':'){  
                  getNthWord(line, 2, result);
                  first_w = result;
                  num_w = 2;
              }
             

              if(check_instruct_op(first_w) != -1)
              {

                  if(check_grp(first_w) == 2){
                      getNthWord(line , num_w + 1, first);
                      first_op = first;
                      writeExtern(&ext, file_name, first_op, dec_address + ic + 1, labelArr, labelArrSize);

                      getNthWord(line , num_w + 2, second);
                      sec_op = second;
                      writeExtern(&ext, file_name, sec_op, dec_address + ic + 2, labelArr, labelArrSize);

                     code_image[ic++] = encode_first_word(first_w, first_op, sec_op, labelArr, labelArrSize);
                     

                     if(check_op_type(first_op, labelArr, labelArrSize) == 5 && check_op_type(sec_op, labelArr, labelArrSize) == 5)
                     {

                         code_image[ic++] = new_word_2r(first_op, sec_op, labelArr, labelArrSize);
                     }
                     
                     else
                     {
                     code_image[ic++] = new_word(check_op_type(first_op, labelArr, labelArrSize), src, first_op, labelArr, labelArrSize);  
                     code_image[ic++] = new_word(check_op_type(sec_op, labelArr, labelArrSize), des, sec_op, labelArr, labelArrSize);
                     }
                  }
                 
                  if(check_grp(first_w) == 1)
                  {
                      getNthWord(line , num_w + 1, first);
                      first_op = first;

                      writeExtern(&ext, file_name, first_op, dec_address + ic + 1, labelArr, labelArrSize);

                      code_image[ic++] = encode_first_word(first_w, NULL, first_op, labelArr, labelArrSize);
                     

                      code_image[ic++] = new_word(check_op_type(first_op, labelArr, labelArrSize), des, first_op, labelArr, labelArrSize);
                  }
                 
                  if(check_grp(first_w) == 0)
                  {

                      code_image[ic++] = encode_first_word(first_w, NULL, NULL, labelArr, labelArrSize);
                  }
              }
             
              else if(check_instruct_op(first_w) == -1)
              {

                   getNthWord(line , num_w + 1, first);
                   
                   i=1;
               

                   if(check_directive_type(first_w) == 1)
                   {
                      if(isInteger(first) == true)
                      {
                          data_image[dc++] = atoi(first);
                          i++;
                      }
                     
                      getNthWord(line , num_w + i, first);
                     
                     
                      while(isInteger(first) == true)
                      {
                         
                         
                          data_image[dc++] = numToBits(first);
                          i++;
       
                          getNthWord(line , num_w + i, first);
                      }
                    }
                   
                 
                  if(check_directive_type(first_w) == 2)
                  {
                     for (i = 1; i < (int)strlen(first) - 1; i++)
                     {

                        data_image[dc++] = first[i];
                     }
                      data_image[dc++] = 0;
                  }
                 
              }
        }
         if(ext != NULL)
          fclose(ext);

       
       outPutFiles(file_name,code_image,data_image,ic,dc,charBase,labelArr,labelArrSize);
   
}

