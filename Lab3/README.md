<h1><center>Lab3_AI23BTECH11017</center></h1>

# Contents of this zip
This compressed folder `Lab3_AI23BTECH11017.zip` contains the following files :

## 1. Lab3_AI23BTECH11017.c
This contains the C program to be used to accomplish this project.

## 2. Makefile
A makefile that compiles th eC code(s) and generates an executabe named `riscv_asm`.

**Note** : _The instructions in the make file are supported on Ubuntu version 20.04_

# Setup 
For usage of this project , follow the steps below:  

1. git clone using   
```bash
git clone https://github.com/saikaushhikp/CS2323-Carch.git
```
2. navigate to project folder  
```bash
cd Lab3/Lab3_AI23BTECH11017
```
3. add the `input.s` file containing the instructions to this folder.

4. compile the code using the following commands:  
```bash
cd make
./riscv_asm
```

5. The `output.hex` will be created in the same folder as `input.s` and will contain the machine code in Hex-form for each instruction in `input.s` file.

6. Detailed information about the project and the code’s
limitations is well-discussed in REPORT.pdf within