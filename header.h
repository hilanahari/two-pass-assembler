#define MAX_FILE_NAME 256
#define MAX_NUMBER 4095
#define MAX_LINE_LENGTH 84
#define ENLARGE_SIZE 2
#define NUM_OF_CHARS 63
#define ARR_SIZE 100
#define IMAGE_SIZE 924
#define WORD_LEN 100
#define ADDRESS 100

typedef enum {false = 0, true = 1} bool;
typedef enum { opcode_m = 480, src_m = 3584} masks;
typedef enum {src = 1, des = 2} src_dest_op;

typedef struct {
    unsigned int bit : 12;
} bitfield;

typedef struct {
  char name[MAX_LINE_LENGTH];
  int address;
}ext_label;

struct Macro{
    char name[MAX_LINE_LENGTH];
    int usedSize;
    int size;
    char* content;
};

typedef struct Macro macro;

struct Label{
  char name[MAX_LINE_LENGTH];
  int adress;
  int typeFlag;
  int data_string;
};

typedef struct Label Label;



/* The function determines if the given string is an integer.
   The paramter is a pointer to a string. */

int isInteger(char*);

/* This function returns an integer that represents the label type of str (if it's a label)
the paramter char* is a pointer to a string to check, Label* has the symbol table and int for the table's size */

int label_type(char*, Label*,int);

/* This function returns the label address using the symbol table (labelArr)
the paramter char* is a pointer to a string to check, Label* has the symbol table and int for the table's size */

int check_label(char*, Label*,int);

/* This function returns an integer that represents the numebr of operands the given instruction is supposed to have
   the paramter char* is a pointer to a string that represents the given instruction*/

int check_grp(char*);

/* This function returns the opcode value of the given instruction
   the paramter char* is a pointer to a string that represents the given instruction*/

int check_instruct_op(char*);

/* This function returns the given operand type
the paramter char* is a pointer to a string that represents the given operand, Label* has the symbol table and int for the table's size*/

int check_op_type(char*, Label*, int);

/* This function creats a new binary word according to the operand and parameters it gets.
the paramter int represents the operand type, next int determines if it's source/ destination,
 char* is a pointer to a string that represents the given operand, Label* has the symbol table and int for the table's size*/

short new_word(int , int , char*, Label*, int);

/*This function creats a new binary word in case both of the operands are registers
both char* point to strings that represents the given operands, Label* has the symbol table and int for the table's size*/

short new_word_2r(char*, char*, Label*, int);

/*This function converts the given values to binary numbers at specific positions in the binary word
bitfield has the previous value of the binary numebr (if there's any), int determines the positions in the binary word that need to be updated
and next int represents the number we need to convert to binary*/

short convertsToBits(bitfield, int, int);

 /* This function creats the first binary word of the given instruction.
  char* represents the instruction name, char* its first operand, char* its second operand, Label* has the symbol table and int for the table's size*/
 

short encode_first_word(char*, char*, char*, Label*, int);

 /* This function converts a string to an integer using atoi and returns its binary represention
 char* points to a string that represents an integer*/

short numToBits (char*);

 /* This function returns the given directive type.
 char* points to a string that represents the directive*/

short check_directive_type(char*);

/*This function extracts the n-th word from a given string
char* points to the given string, int is the index of the word to be extracted and char* is a pointer to a buffer
where the extracted word will be stored*/

void getNthWord(char*, int , char*);

/* This function goes through the given file (line by line) and converts its source code to its binary represention.
FILE* is the file we need to convert, Label* has the symbol table, int for the table's size, char* has the given file name. */


void finalPass(FILE*, Label*, int, char*);

/* This function writes the operand's name and address to the .ext file, if it's an extern label.
FILE** is the .ext file (created on the first use), char* is the source file name, char* the operand, long its address,
Label* has the symbol table and int for the table's size */

void writeExtern(FILE**, char*, char*, long, Label*, int);

/* This function checks that every label used as an operand was defined or declared as extern (1 if so, otherwise 0).
FILE* is the file to check, Label* has the symbol table and int for the table's size */

int checkOperandLabels(FILE*, Label*, int);


void outPutFiles(char*,short int*,short int*,int,int,char*,Label*,int);
/*
this function recives string short int array two ints string label arr and int and doesnt return anything
the goal of this function is to create the output files using the arrays its recives
*/
void bitAnalyze(short int,int*,int*);
/*
this function recives short int and two pointers to int and doenst returns anything
the goal of this function is to use bitwise operators so we could get the right numbers to convert to base64 later
*/
void numToChar(short int,short int,char*,char*,char*);
/*
this function recives two short ints and three pointers to char
the goal of this function is to converts the binary code to base64 leters
*/


int macroHandlare(FILE*,FILE*);
/*
this function recives two pointer to files and return a number,
the goal of this function is spread the macros in the input file and write to output file the content after the macro spread
*/
void removeNewLine(char*);
/*
this function recives a string and removes the end of line characters from its end
*/
int addLineToMacro(macro*,char*);
/*
this function recives a macro and a line and adds the line to the macro content, returns 1 if it succeeded 0 otherwise
*/
void freeMacros(macro*,int);
/*
this function recives an array of macros and its length and frees all of its memory
*/
int assembleFile(char*);
/*
this function recives a file name without extension and runs all the assembler stages on it, returns 1 if it succeeded 0 otherwise
*/
macro createNewMacro(char*);
/*
this function recives pointer to char and returns a macro
the goal of this function is to create a macro which his name in the input the function recives
*/
Label* createLabelTable(FILE*, int*,int*,int*,int*);
/*
this function recives a poiner to file and four pointers to int and return a label arr
the goal of this function is to create an array of labels in which we could use later on in the binary coding part
*/


int is_empty_line(const char*);
/*
this function recives a const string and returns 1 if the line is empty or have only whitespaces 0 otherwise
*/

Label createNewLabel(char*,int);
/*
this function recives a pointer to char and an int and return a label
the goal of this function is to create a label and determined its name adress and proparties
*/

int checkLabel(char*,int);
/*
this function receives a string and an int and returns an int
the goal of this function is to check if the label is valid
*/

int checkLabelLatters(char*,int,int);
/*
this function receives a string and an two ints and returns an int
the goal of this function is to check if the label length and content
*/

void printLabel(Label);

int checkDataParam(char*);
/*
this function recives a pointer to char and return an int
the goal of this function is to count the amount of numbers that follow the .data instruction
*/

void analyzeLine(int*,char*);
/*
this function recives two pointers to int and returns nothing
the goal of this function is the check how many lines it will take to code each row
*/

int checkValidCommand(char*,int);
/*
this function recives a pointer to char and int and return an int
the goal of this function is to check if the line read from the file is valid if not returns 0
*/

void checkNumber(char*,int,int*);
/*
this function recives a pointer to char and two pointers to int and returns nothing
the goal of this function is to check if all the numbers that we extract from the line are valid numbers
*/

int checkCommas(char*,int);
/*
this function recives pointer to char and int and returns int
the goal of this function is the check if the commas are located in propar places, if not returns 0
*/

void checkValidData(char*,int*,int);
/*
this function recives a ponter to char, pointer to int and int and returns nothing
the goal of this function is to check if the numbers extracted from the line are in the valid range defined in the instructions
*/

void checkRegister(char*,int,int*);
/*
this function recives pointer to char, int and pointer to int and returns nothing
the goal of this function is the check if the numbers of the registers arre in the valid range defined in the instructions
*/

void checkSecondGroup(char**,int,int*,int,int);
/*
this function recives pointer to pointer to char, three ints and pointer to int and returns nothing
the goal of this function is to check the validation of the second group of commands defined in the instrucions
*/

void checkFirstGroup(char**,int,int*,int,int);
/*
this function recives pointer to pointer to char, three ints and pointer to int and returns nothing
the goal of this function is to check the validation of the first group of commands defined in the instrucions
*/

void checkLastGroup(int,int* ,int,int);
/*
this function recives three ints and pointer to int and returns nothing
the goal of this function is to check the validation of the last group of commands defined in the instrucions
*/

int checkEntryExtern(int,int* ,int,int);

/*
this function recives three ints and pointer to int and returns nothing
the goal of this function is to check the validation of the entry and extern commands defined in the instrucions
*/

int lableTableCorrection(Label*,char** ,int, int,int*);

/*
this function recives label arr two ints,pointer to int and pointer to array of chars and returns 1 if every entry label was defined, 0 otherwise
the goal of the function is to update the data of the label array that we created after finishing to analyze all data
*/

void analyzeFirstGroup(char**,int,int*);
/*
this function recives array of strings, int, pointer to int and returns nothing
the goal of this function is the analyze the first instuction group defined in the instructions and the determined how many lines it will take to code the command
*/

int checkValidParam(char**,int,int,int,char*);

/*
this function recives an array of string three ints and a pointer to char and returns int
the goal of this function is to check the validation the the line it recives, if it finds a mistake will return 0
*/
