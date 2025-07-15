/* The RISC-V assembler which converts a given line of instruction to a 32-bit Hexadecimal value
ofcourse there are some limitations as compared to the RIPES simulator*/
//defining the standard libraries required
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#define MAX_Labels 100000
//a void function to add a label and its line number
void add_label(char *name, int address);

/*an int function to get the line number of first occurance 
a label from the stored labels data*/
int find_label_address(char *name);

//a fucntion to return TRUE if a string is a perfect INTEGER
bool is_integer(char *str);

//a function to check if the string is a hexadecimal number
bool is_hexadecimal(char *str);

//a function to check if the string is a perfect string literal
bool is_perfect_string(char *str);

// a function to return the register order number with alias
int reg_num(char *reg);

//a function to print error on terminal in case of repeated labels
void error_message(void);

// msb extender function
int sign_extend(int imm, int bits);

// machine code generator for each type of instruction
unsigned int construct_r_type(unsigned int func7,unsigned int rs2,unsigned int rs1,unsigned int func3,unsigned int rd,unsigned int opcode);
unsigned int construct_i_type(int imm,unsigned int rs1,unsigned int func3,unsigned int rd,unsigned int opcode);
// machine code generator for srli, slli, srai instructions
unsigned int construct_i_shift_type(int imm,unsigned int rs1,unsigned int func3,unsigned int func6,unsigned int rd,unsigned int opcode);
unsigned int construct_s_type(int imm,unsigned int rs2,unsigned int rs1,unsigned int func3,unsigned int opcode);
unsigned int construct_u_type(int imm,unsigned int rd,unsigned int opcode);
//machine code generator for positive immediates of B-type
unsigned int construct_b_type_positive(unsigned int imm,unsigned int rs2_num,unsigned int rs1_num,unsigned int func3,unsigned int opcode);
//machine code generator for negative immediates of B-type
unsigned int construct_b_type_negative(int imm, unsigned int rs2_num, unsigned int rs1_num, unsigned int func3, unsigned int opcode);
unsigned int construct_j_type_positive(unsigned int imm,unsigned int rd,unsigned int opcode);


/* a structure named Instruction to have a look 
into attributes of a few supported RISC-V instrcutions*/
typedef struct Instruction
{
    char name[7];		// name of an instruction
    unsigned int opcode;	//opcode for that instruction
    unsigned int func3;		// func3 values of that instruction
    unsigned int func7; 	// func7 values of that instruction
    char type;	//the type of instruction stored in ' char name[7] ' eg:R or B etc
}Instruction;

// Defining the instructions as a list with it's attributes as stated in the struct defination
struct Instruction instructions[]={
    {"add", 0x33,0x0,0x00,'R'},{"sub", 0x33,0x0,0x20,'R'},{"and", 0x33,0x7,0x00,'R'},
    {"or",  0x33,0x6,0x00,'R'},{"xor", 0x33,0x4,0x00,'R'},{"sll", 0x33,0x1,0x00,'R'},
    {"srl", 0x33,0x5,0x00,'R'},{"sra", 0x33,0x5,0x20,'R'},{"addi",0x13,0x0,0x00,'I'},
    {"andi",0x13,0x7,0x00,'I'},{"ori", 0x13,0x6,0x00,'I'},{"xori",0x13,0x4,0x00,'I'},
    {"slli",0x13,0x1,0x00,'s'},{"srli",0x13,0x5,0x00,'s'},{"srai",0x13,0x5,0x10,'s'},
    {"ld",  0x03,0x3,0x00,'I'},{"lw",  0x03,0x2,0x00,'I'},{"lh",  0x03,0x1,0x00,'I'},
    {"lb",  0x03,0x0,0x00,'I'},{"lwu", 0x03,0x6,0x00,'I'},{"lhu", 0x03,0x5,0x00,'I'},
    {"lbu", 0x03,0x4,0x00,'I'},{"sd",  0x23,0x3,0x00,'S'},{"sw",  0x23,0x2,0x00,'S'},
    {"sh",  0x23,0x1,0x00,'S'},{"sb",  0x23,0x0,0x00,'S'},{"jalr",0x67,0x0,0x00,'I'},
	{"lui", 0x37,0x0,0x00,'U'},{"beq", 0x63,0x0,0x00,'B'},{"bne", 0x63,0x1,0x00,'B'},
	{"blt", 0x63,0x4,0x00,'B'},{"bge", 0x63,0x5,0x00,'B'},{"bltu",0x63,0x6,0x00,'B'},
	{"bgeu",0x63,0x7,0x00,'B'},{"jal", 0x6F,0x0,0x00,'J'}
	};


//#define NUM_INSTRUCTIONS (sizeof(instructions))
//globalizing the number of instructions in the list
unsigned int NUM_INSTRUCTIONS =(sizeof(instructions)/(sizeof(instructions[0])));

/* a strcuture to have a look at the occurances of labels 
in the instructions given along with their line numbers*/
typedef struct Label
{
    char name[21];		// name of a label 
    int address;		// line number of that label occured
} Label;

// Array to store labels
struct Label labels[MAX_Labels];	
/* a max of 100 labels along with their attributes
as stated in structure can be stored*/
int label_count = 0;		// initializing number of labels stored in the struct(or in the array)

void add_label(char *name, int address)
{
	strcpy(labels[label_count].name, name); 
	/*copies the name of the label from "name" into the 
	array "labels under label count as the index and name
	as it's attribute as specified in the structure Label*/
    labels[label_count].address = address; // line number of the identified label appended
    label_count++;	// label count updated and hence stoing the number of labels found
}

int find_label_address(char *name)
{
    for (int i = 0; i < label_count; i++)
	{
        if(strcmp(name, labels[i].name) == 0)
		{
            return labels[i].address;
        }
    }
    return -1; // If label not found
}

bool is_integer(char *str)
{
    // Check if the string is empty
    if (str == NULL || *str == '\0')
        return false;

    // If the first character is a sign, skip it
    if (*str == '+' || *str == '-') 
        str++;
    
     // Ensure there is at least one digit after the sign
    if (*str == '\0')
        return false;
   
    for (int iter=0;str[iter] !='\0';iter++)
	{
		// check rest of the string should be all digits
        if (!isdigit(str[iter]))
            return false;
    }
    return true;
}

bool is_hexadecimal(char *str)
{
    // Check if the string starts with "0x" or "0X"
    if(strlen(str)>2&& str[0]=='0'&& (str[1]=='x' || str[1]=='X'))
	{
        for(int iter=2;str[iter]!='\0';iter++)
		{
			// check rest of the string should be all digits or A-F or a-f
            if(!isxdigit(str[iter]))
                return false;
        }
        return true;
    }
    return false;
}

bool is_perfect_string(char *str)
{
    // Check if it's neither a decimal nor a hexadecimal number
    return (!is_integer(str) && !is_hexadecimal(str));
}

int reg_num(char *reg)
{
    if(strcmp(reg,"x0")==0 ||strcmp(reg, "zero")==0)
        return 0;
    else if(strcmp(reg,"x1")==0 ||strcmp(reg,"ra")==0)
        return 1;
    else if(strcmp(reg,"x2")==0 ||strcmp(reg,"sp")==0)
        return 2;
    else if(strcmp(reg,"x3")==0 ||strcmp(reg,"gp")==0)
        return 3;
    else if(strcmp(reg,"x4")==0 ||strcmp(reg,"tp")==0)
        return 4;
    else if(strcmp(reg,"x5")==0 ||strcmp(reg,"t0")==0)
        return 5;
    else if(strcmp(reg,"x6")==0 ||strcmp(reg,"t1")==0)
        return 6;
    else if(strcmp(reg,"x7")==0 ||strcmp(reg,"t2")==0)
        return 7;
    else if(strcmp(reg,"x8")==0 ||strcmp(reg,"s0")==0 ||strcmp(reg,"fp")==0)
        return 8;
    else if(strcmp(reg,"x9")==0 ||strcmp(reg,"s1")==0)
        return 9;
    else if(strcmp(reg,"x10")==0 ||strcmp(reg,"a0")==0)
        return 10;
    else if(strcmp(reg,"x11")==0 ||strcmp(reg,"a1")==0)
        return 11;
    else if(strcmp(reg,"x12")==0 ||strcmp(reg,"a2")==0)
        return 12;
    else if(strcmp(reg,"x13")==0 ||strcmp(reg,"a3")==0)
        return 13;
    else if(strcmp(reg,"x14")==0 ||strcmp(reg,"a4")==0)
        return 14;
    else if(strcmp(reg,"x15")==0 ||strcmp(reg,"a5")==0)
        return 15;
    else if(strcmp(reg,"x16")==0 ||strcmp(reg,"a6")==0)
        return 16;
    else if(strcmp(reg,"x17")==0 ||strcmp(reg,"a7")==0)
        return 17;
    else if(strcmp(reg,"x18")==0 ||strcmp(reg,"s2")==0)
        return 18;
    else if(strcmp(reg,"x19")==0 ||strcmp(reg,"s3")==0)
        return 19;
    else if(strcmp(reg,"x20")==0 ||strcmp(reg,"s4")==0)
        return 20;
    else if(strcmp(reg,"x21")==0 ||strcmp(reg,"s5")==0)
        return 21;
    else if(strcmp(reg,"x22")==0 ||strcmp(reg,"s6")==0)
        return 22;
    else if(strcmp(reg,"x23")==0 ||strcmp(reg,"s7")==0)
        return 23;
    else if(strcmp(reg,"x24")==0 ||strcmp(reg,"s8")==0)
        return 24;
    else if(strcmp(reg,"x25")==0 ||strcmp(reg,"s9")==0)
        return 25;
    else if(strcmp(reg,"x26")==0 ||strcmp(reg,"s10")==0)
        return 26;
    else if(strcmp(reg,"x27")==0 ||strcmp(reg,"s11")==0)
        return 27;
    else if(strcmp(reg,"x28")==0 ||strcmp(reg,"t3")==0)
        return 28;
    else if(strcmp(reg,"x29")==0 ||strcmp(reg,"t4")==0)
        return 29;
    else if(strcmp(reg,"x30")==0 ||strcmp(reg,"t5")==0)
        return 30;
    else if(strcmp(reg,"x31")==0 ||strcmp(reg,"t6")==0)
        return 31;
    else
    	return -1;	// no match found
}

void error_message(void)
{
	for(int i=0;i<label_count;i++)
	{
		for(int j=i+1;j<label_count;j++)
		{
			if(strcmp(labels[j].name, labels[i].name) == 0)
			{
				printf("Error line %d: Repeated label \" %s \"\n",((labels[j].address)+4)/4,labels[j].name);
			}
		}
	}
	return;
}

int sign_extend(int imm, int bits) 
{
    int mask = 1 << (bits - 1);
    int extended_imm = (imm ^ mask) - mask;
    return extended_imm;
}

unsigned int construct_r_type(unsigned int func7,unsigned int rs2,unsigned int rs1,unsigned int func3,unsigned int rd,unsigned int opcode)
{
	unsigned int machine_code=(func7 << 25) | (rs2 << 20) | (rs1 << 15) | (func3 << 12) | (rd << 7) | opcode;
    return machine_code;
}

unsigned int construct_i_type(int imm,unsigned int rs1,unsigned int func3,unsigned int rd,unsigned int opcode)
{
    unsigned int machine_code=(imm << 20) | (rs1 << 15) | (func3 << 12) | (rd << 7) | opcode;
    return machine_code;
}

unsigned int construct_i_shift_type(int imm,unsigned int rs1,unsigned int func3,unsigned int func6,unsigned int rd,unsigned int opcode)
{
    int imm_low= ((imm << 6) >> 6);
    unsigned int machine_code=(func6 << 26) | imm_low << 20 | (rs1 << 15) | (func3 << 12) | (rd << 7) | opcode;
    return machine_code;
}

unsigned int construct_s_type(int imm,unsigned int rs2,unsigned int rs1,unsigned int func3,unsigned int opcode)
{
    int imm_11_5=(imm >> 5) & 0x7F;
    int imm_4_0= ((imm << 7) >> 7)& 0x1F;
    unsigned int machine_code=(imm_11_5 << 25) | (rs2 << 20) | (rs1 << 15) | (func3 << 12) | (imm_4_0 << 7) | opcode;
    return machine_code;
}

unsigned int construct_u_type(int imm,unsigned int rd,unsigned int opcode)
{
    unsigned int machine_code=(imm << 12) | (rd << 7) | opcode;
    return machine_code;
}

unsigned int construct_b_type_positive(unsigned int imm,unsigned int rs2_num,unsigned int rs1_num,unsigned int func3,unsigned int opcode)
{
	unsigned int imm_12= ((imm << 19) >> 31) & 0x1;
	unsigned int imm_10_5= ((imm << 21) >> 26) & 0x3F;
	unsigned int imm_4_1= ((imm << 27) >> 28) & 0xF;
	unsigned int imm_11= ((imm << 20) >> 31) & 0x1;
	
	unsigned int machine_code = (imm_12 << 31) | (imm_10_5 << 25) | (rs2_num << 20) | (rs1_num << 15) | (func3 << 12) | (imm_4_1 << 8) | (imm_11 << 7) | opcode;
	return machine_code;
}

unsigned int construct_b_type_negative(int imm, unsigned int rs2_num, unsigned int rs1_num, unsigned int func3, unsigned int opcode)
{
    // Sign-extend the immediate value to 13 bits
    imm = sign_extend(imm, 13);
    unsigned int imm_12 = ((imm << 19) >> 31 ) & 0x1;
    unsigned int imm_10_5 = ((imm << 21) >>26) & 0x3F;
    unsigned int imm_4_1 = ((imm << 27)>> 28) & 0xF;
    unsigned int imm_11 = ((imm << 20) >> 31) & 0x1;

    unsigned int machine_code = (imm_12 << 31) | (imm_10_5 << 25) | (rs2_num << 20) | (rs1_num << 15) | (func3 << 12) | (imm_4_1 << 8) | (imm_11 << 7) | opcode;
    return machine_code;
}

unsigned int construct_j_type_positive(unsigned int imm,unsigned int rd,unsigned int opcode)
{
	imm = imm >>1;
	int imm_20= (imm << 12) >> 31;
	int imm_10_1= imm & 0x3FF;
	int imm_11= (imm << 21 )>>31;
	int imm_19_12= (imm << 12) >> 24;

	unsigned int machine_code = (imm_20 << 31) | (imm_10_1 << 21) | (imm_11 << 20) | (imm_19_12 << 12) | (rd << 7) | opcode;
	return machine_code;
}

int main(void)
{
    FILE *input_file, *output_file;	//file pointers
    char line[100];
    
    //opening the files
    input_file = fopen("input.s", "r");
    output_file = fopen("output.hex", "w");
    
    if (input_file ==NULL ||output_file == NULL)
	{
        puts("Error opening file: No such file or directory");
        fclose(input_file);
        return 1;
    }
    
    //read the input file to search for labels and store them
    int address=0;
    while (fgets(line, sizeof(line), input_file))
	{
        char label[21] = {0};
        // Check if the line contains a label (format: "label:")
        if(strchr(line,':') !=NULL)
        {
        	sscanf(line, "%[^:]:", label);
        	add_label(label,address);
		}
		address+=4;
    }

    // Rewind the file to process instructions
    rewind(input_file);
    
    int Address=0;
    error_message();
    while (fgets(line, sizeof(line), input_file))
	{
        char instruction[7]={0},rd[5]={0},rs1[5]={0},imm_str[21]={0},label[21]={0};
	bool offset=strchr(line,'(')!=NULL;
	bool colon=strchr(line,':')!=NULL;
	bool lui=strstr(line,"lui")!=NULL;
	bool jal=strstr(line,"jal")!=NULL;
	bool jalr=strstr(line,"jalr")!=NULL;
        unsigned int machine_code=0;
        int num_to_read=0,num_read=0;
        //scan each line of file to tokenize the line
        if(colon)
        {
        	if(offset)
        	{
        		num_to_read=4;
        		num_read=sscanf(line, "%[^:]: %[^ ] %[^,], %[^(](%[^)])", label, instruction, rd, imm_str, rs1);
        		num_read--;
			}
			else if((lui || jal) && !jalr)
			{
				num_to_read=3;
				num_read=sscanf(line, "%[^:]: %[^ ] %[^,], %s", label, instruction, rd, imm_str);
				num_read--;
			}
			else
			{
				num_to_read=4;
				num_read=sscanf(line, "%[^:]: %[^ ] %[^,], %[^,], %s", label, instruction, rd, rs1, imm_str);
				num_read--;
			}
		}
		else
		{
		if(offset)
        	{
        		num_to_read=4;
        		num_read=sscanf(line, "%s %[^,], %[^(](%[^)])", instruction, rd, imm_str, rs1);
			}
			else if((lui || jal) && !jalr)
			{
				num_to_read=3;
				num_read=sscanf(line, "%s %[^,], %s", instruction, rd, imm_str);
			}
			else
			{
				num_to_read=4;
				num_read=sscanf(line, "%s %[^,], %[^,], %s", instruction, rd, rs1, imm_str);
			}
		}
        
		//printf("%s %s %s %s\n\n",instruction,rd,rs1,imm_str);
		
        int rd_num=reg_num(rd);
        int rs1_num=reg_num(rs1);
        int rs2_num=0,imm=0,instruction_not_found=0;

        for(int iter=0;iter<NUM_INSTRUCTIONS;iter++)
		{
			if(num_read==num_to_read)
			{
	            if(strcmp(instruction, instructions[iter].name)==0)
				{
	                if(instructions[iter].type=='R')
					{
						rs2_num=reg_num(imm_str);
						if(rs2_num!=-1 && rs1_num!=-1 && rd_num!=-1)
						{
		                    machine_code=construct_r_type(instructions[iter].func7,rs2_num,rs1_num,instructions[iter].func3,rd_num,instructions[iter].opcode);
		                    fprintf(output_file, "%08x\n",machine_code);
		                    break;
		                }
		                else
		                {
		                	printf("Error Line %d: Invalid Register usage \n",(Address+4)/4);
	                        fprintf(output_file,"Error Line %d: Invalid Register usage \n",(Address+4)/4);
						}
	                }
					else if(instructions[iter].type=='I')
					{
	                    imm=atol(imm_str);
	                    if(rs1_num!=-1 && rd_num !=-1)
	                    {
		                    if(imm>=-2048 && imm<2048)
		                    {
		                    	machine_code=construct_i_type(imm,rs1_num,instructions[iter].func3,rd_num,instructions[iter].opcode);
								fprintf(output_file, "%08x\n",machine_code);
								break;
							}
							else
		                    {
		                    	printf("Error Line %d: Out of bound Numeral \" %d \"\n",(Address+4)/4,imm);
		                        fprintf(output_file,"Error Line %d: Out of bound Numeral \" %d \"\n",(Address+4)/4,imm);
							}
						}
						else
		                {
		                	printf("Error Line %d: Invalid Register usage \n",(Address+4)/4);
	                        fprintf(output_file,"Error Line %d: Invalid Register usage \n",(Address+4)/4);
						}
	                }
	                else if(instructions[iter].type=='s')
					{
	                    imm=atol(imm_str);
	                    if(rs1_num !=-1 && rd_num!=-1)
	                    {
		                    if(imm>=0 && imm<64)
		                    {
		                    	machine_code=construct_i_shift_type(imm,rs1_num,instructions[iter].func3,instructions[iter].func7,rd_num,instructions[iter].opcode);
								fprintf(output_file, "%08x\n",machine_code);
								break;
							}
		                    else
		                    {
		                    	printf("Error Line %d: Out of bound Numeral \" %d \"\n",(Address+4)/4,imm);
		                        fprintf(output_file,"Error Line %d: Out of bound Numeral \" %d \"\n",(Address+4)/4,imm);
							}
						}
						else
		                {
		                	printf("Error Line %d: Invalid Register usage \n",(Address+4)/4);
	                        fprintf(output_file,"Error Line %d: Invalid Register usage \n",(Address+4)/4);
						}
	                }
					else if(instructions[iter].type=='S')
					{
	                    rs2_num=reg_num(rd);
	                    imm=atol(imm_str);
	                    if(rs1_num!=-1&&rs2_num!=-1)
	                    {
		                    if(imm>=-2048 && imm<2048)
		                    {
		                    	machine_code=construct_s_type(imm,rs2_num,rs1_num,instructions[iter].func3,instructions[iter].opcode);
								fprintf(output_file, "%08x\n",machine_code);
								break;
							}
		                    else
		                    {
		                    	printf("Error Line %d: Out of bound Numeral \" %d \"\n",(Address+4)/4,imm);
		                        fprintf(output_file,"Error Line %d: Out of bound Numeral \" %d \"\n",(Address+4)/4,imm);
							}
						}
						else
		                {
		                	printf("Error Line %d: Invalid Register usage \n",(Address+4)/4);
	                        fprintf(output_file,"Error Line %d: Invalid Register usage \n",(Address+4)/4);
						}
	                }
	                else if(instructions[iter].type=='U')
					{
						imm = strtol(imm_str,NULL,10);
	                    //imm = strtol(imm_str,NULL,16);  // Immediate value for U-type in hex
	                    if(rd_num!=-1)
	                    {
		                    if(imm>=0 && imm<1048576)
		                    {
		                    	machine_code=construct_u_type(imm,rd_num,instructions[iter].opcode);
								fprintf(output_file, "%08x\n",machine_code);
								break;
							}
							else
		                    {
		                    	printf("Error Line %d: Out of bound Numeral \" %d \"\n",(Address+4)/4,imm);
		                        fprintf(output_file,"Error Line %d: Out of bound Numeral \" %d \"\n",(Address+4)/4,imm);
							}
						}
						else
		                {
		                	printf("Error Line %d: Invalid Register usage \n",(Address+4)/4);
	                        fprintf(output_file,"Error Line %d: Invalid Register usage \n",(Address+4)/4);
						}
	                }
	                else if(instructions[iter].type=='J')
	                {
	                	if(rd_num!=-1)
	                	{
		                	if (is_perfect_string(imm_str))
							{// Handle the case where the immediate is a label
		                        int label_address = find_label_address(imm_str);
		                        if (label_address != -1)
								{
		                            imm = (label_address - Address);
									machine_code = construct_j_type_positive(imm, rd_num, instructions[iter].opcode);
									fprintf(output_file, "%08x\n",machine_code);
									break;
		                        }
								else
								{
		                            printf("Error Line %d: Undefined label \" %s \"\n",(Address+4)/4, imm_str);
		                            fprintf(output_file,"Error Line %d: Undefined label \" %s \"\n",(Address+4)/4, imm_str);
		                        }
		                    }
		                    else 
		                    {
		                    	imm = /*is_hexadecimal(imm_str) ? strtol(imm_str, NULL, 16) :*/atol(imm_str);
		                    	machine_code = construct_j_type_positive(imm, rd_num, instructions[iter].opcode);
								fprintf(output_file, "%08x\n",machine_code);
								break;
							}
						}
						else
		                {
		                	printf("Error Line %d: Invalid Register usage \n",(Address+4)/4);
	                        fprintf(output_file,"Error Line %d: Invalid Register usage \n",(Address+4)/4);
						}
					}
					else if(instructions[iter].type=='B')
					{
						rs1_num=reg_num(rd);
	                	rs2_num=reg_num(rs1);
	                	if(rs1_num!=-1 && rs2_num!=-1)
	                	{
		                    if(is_perfect_string(imm_str))
							{// Handle the case where the immediate is a label
		                        int label_address = find_label_address(imm_str);
		                        if (label_address != -1)
								{
		                            imm = (label_address - Address);
		                            if(imm<0)
									{
										machine_code = construct_b_type_negative(imm, rs2_num, rs1_num, instructions[iter].func3, instructions[iter].opcode);
										fprintf(output_file, "%08x\n",machine_code);
										break;
									}
									else
									{
										machine_code = construct_b_type_positive(imm, rs2_num, rs1_num, instructions[iter].func3, instructions[iter].opcode);
										fprintf(output_file, "%08x\n",machine_code);
										break;
									}
		                        }
								else
								{
		                            printf("Error Line %d: Undefined label \" %s \"\n",(Address+4)/4, imm_str);
		                            fprintf(output_file,"Error Line %d: Undefined label \" %s \"\n",(Address+4)/4, imm_str);
		                        }
		                    }
							else
							{
								//Immediate is a number (decimal or hex)
		                        imm = /*is_hexadecimal(imm_str) ? strtol(imm_str, NULL, 16) :*/atol(imm_str);
		                        machine_code = construct_b_type_positive(imm, rs2_num, rs1_num, instructions[iter].func3, instructions[iter].opcode);
		                        fprintf(output_file, "%08x\n",machine_code);   
		                        break;                     
		                    }
		                }
		                else
		                {
		                	printf("Error Line %d: Invalid Register usage \n",(Address+4)/4);
	                        fprintf(output_file,"Error Line %d: Invalid Register usage \n",(Address+4)/4);
						}
	                }
	            }            
	            else
	            {
	            	instruction_not_found+=1;
	            	if(instruction_not_found==NUM_INSTRUCTIONS)
	            	{
	            		printf("Error Line %d: Un-identified Instruction \" %s \"\n",(Address+4)/4, instruction);
						fprintf(output_file,"Error Line %d: UN-identified Instruction \" %s \"\n",(Address+4)/4, instruction);
					}
				}
			}
			else
			{
				//printf("Error Line %d: Mis-match of expected number of operands \n",(Address+4)/4);
				//fprintf(output_file,"Error Line %d: Mis-match of expected number of operands \n",(Address+4)/4);
				printf("Error Line %d\n",(Address+4)/4);
				fprintf(output_file,"Error Line %d\n",(Address+4)/4);
				break;
			}
        }
        /*fprintf(output_file, "%08x\n",machine_code);
        break;*/
        Address+=4;
    }

    fclose(input_file);
    fclose(output_file);
    return 0;
}
