.data
# Data input
.dword 5,10,40,68,67,4678,8764,250000,150000,0,9  #a random example data
.text
# Initialize x3 with 0x10000000
lui x3, 0x10000
#base address of input data stored
#count of total GCD calculations
ld x4, 0(x3)
#address for storing results
addi x5, x3, 0x200
#x3 value changed:now points to next value
addi x3,x3,8
# oop-count intialized to 0 @ x6
addi x6,x0,0
main_loop:
    #loding 1st pair
    ld x7, 0(x3)           #x7 = input1
    ld x8, 8(x3)           #x8 = input2
    #if any number=0 -> GCD =0
    beq x7,x0,zero_case_gcd
    beq x8,x0,zero_case_gcd
    #GCD Calculation using subtraction
gcd_calculation:
    #our calculator can count gcd if 1st num in a pair>2nd num
    #else we get wrong results, hence a swaping case set-up
    blt x7,x8,swap_num
    sub x7,x7,x8     #x7 = x7-x8
    bne x7,x0,gcd_calculation  #if x7!=0, calculation loop continues
    #x7 is 0 now ->x8 holds this gcd
    jal x0,gcd_storage
swap_num:
    #temporary variable created @ x9 to swap x7,x8 if x7<x8
    addi x9,x7,0
    addi x7,x8,0
    addi x8,x9,0
    #clean-up your register of temporary variable created
    addi x9,x0,0
    jal x0,gcd_calculation
    #sending swaped values back for calculations
zero_case_gcd:
    addi x8,x0,0
    #if any number=0 -> GCD = 0
gcd_storage:
    sd x8,0(x5)
    #gcd stored
    addi x6,x6,1
    #loop count updated
    #if counter = total need of calculations to be made ->stop
    bge x6,x4,end_main_loop   #If loop counter >= count, exit the loop
    addi x5,x5,8
    #storage register now points to next location
    #to store upcoming GCDs  
    addi x3,x3,16
    #data register now points to next pair of number location
    #to load & calculate next gcd
    jal x0,main_loop
    # repeating loop for the next pair
end_main_loop:
    beq x0,x0,end_main_loop