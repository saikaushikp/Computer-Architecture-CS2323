#data segment started here, 
# inputs follow the syntax as requried by the problem statement
.data
.dword 3,4, 4,2, 3,1,2,4, 1,1,1,2, 2,3,1,1, 1,2, 2,2, 3,4, 4,1

.text
lui x3, 0x10000 #input address initialized to 0x10000000

#below code initializes output address
srli x4, x3, 4
addi x4, x4, 0x400
slli x4, x4, 4 #x4 has 0x10004000

#loading dimentions of the matrices for computation
ld s1, 0(x3)
ld s2, 8(x3)
ld s3, 16(x3)
ld s4, 24(x3)
#initalizing the resultant matrix dimentions
addi s5, x0, 0
addi s6, x0, 0
#if matrices are incompatible of multiplication, error_exit
bne s3, s2, error_exit  
beqz s1, error_exit
beqz s2, error_exit
beqz s3, error_exit
beqz s4, error_exit

#storing resultant matrix dimentions
sd s1, 0(x4)
addi x4, x4, 8
sd s4, 0(x4)
addi x4, x4, 8 #from now, elements of matirx are going to be stored


#function to compute matrix multiplication
mmult:
    #storing mem address of A, B, C
    #mem of A in a2
    mv a2, x3 
    addi a2, a2, 32
    #mem of B in a3
    #logic to traverse in the memorires
    mul t3, s1, s2
    mv a3, a2
    for_loop_1:
        addi a3, a3, 8
        addi t3, t3, -1
        bnez t3, for_loop_1
    
    addi t3, x0, 0 #clearing the register for reuse of temporary
    #mem of C in a4
    mv a4, x4
    
    addi t0, x0, 0 #outer loop iterator "i" --the row iterator
    loop_out:
        addi t1, x0, 0 #outer loop iterator "j" --the column iterator
        loop_in:
            addi t2, x0, 0        #initializing C[i][j]
            addi t3, x0, 0        #innermost loop iterator "k" --the summation iterator
            loop_add:
                addi t4, x0, 0        #for getting A[i][k]
                addi t5, x0, 0        #for getting B[k][j]
                
                #methods to traverse through memories,

                mul t6, t0, s2
                #sub t6, t6, t0
                add t6, t6, t3 #t6 stores number of mem address to trverse
                loop_A_mem:
                    bge x0, t6, load_A
                    addi a2, a2, 8
                    addi t6, t6, -1
                    bnez t6, loop_A_mem
                load_A:
                    ld t4, 0(a2)    #got A[i][j]
                
                #re-initializing a2 with mem of A in a2
                mv a2, x3 
                addi a2, a2, 32
                
                
                mul t6, t3, s4
                #sub t6, t6, t3
                add t6, t6, t1    #t6 stores number of mem address to trverse
                loop_B_mem:
                    bge x0, t6, load_B
                    addi a3, a3, 8
                    addi t6, t6, -1
                    bnez t6, loop_B_mem
                load_B:
                    ld t5, 0(a3)    #got B[k][j]
                
                #re-initializing a2 with mem of A in a2
                #logic to traverse in the memorires for a3
                mul t6, s1, s2
                mv a3, a2
                for_loop_temp:
                    addi a3, a3, 8
                    addi t6, t6, -1
                    bnez t6, for_loop_temp
                
                
                mul t4, t4, t5        #t4 store the multipier A[i][k]*B[k][j]
                add t2, t2, t4
                addi t3, t3, 1
                bne t3, s3, loop_add
                
            sd t2, 0(a4)
            addi a4, a4, 8
            addi t1, t1, 1
            bne t1, s4, loop_in
            
        addi t0, t0, 1
        bne t0, s1, loop_out
    
jal x0, exit    

error_exit:
    sd s5, 0(x4)
    sd s6, 8(x4)
    nop
    
exit:
    nop
