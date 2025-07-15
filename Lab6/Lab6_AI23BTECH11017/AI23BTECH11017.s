#.data
#.dword 11, 52
#.dword 3
#.dword 0x3fd2c00000000000, 0x40a22676f31205e7
#.dword 0x409fa0cf5c28f5c3, 0x4193aa8fc4f0a3d7
#.dword 0x40e699d2003eea21, 0x420e674bcb5a1877

# Main assembly code
.text

# Initializing the base address for the data segment
lui x3, 0x10000            # Loading upper immediate for data segment
addi x3, x3, 0x0           # x3 = 0x10000000

# Load exponent and mantissa bits in x4, x5 respectivly
ld x4, 0(x3)
ld x5, 8(x3)               #mantissa bits

#number of floating-point pairs
ld x6, 0x10(x3)            #x6 = number of floating point pairs

# Address offset for input pairs
addi x7, x3, 0x18          #Starting address for floating point pairs (0x10000010 + 8 for pair count)

# Base output address
lui x10, 0x10000           # Loading upper immediate for output
addi x10, x10, 0x200       # x10 = 0x10000200 (start of output)

#Looping over floating-point pairs
loop:
    # Branch if number of pairs is zero
    beq x6, x0, end        # Exit if no more pairs

    ld x8, 0(x7)            # Load first number in pair (input11)
    ld x9, 8(x7)            # Load second number in pair (input12)
    
    #if the sum of exponent and mantissa bits exceeds 63
    add x30, x4, x5
    addi x30, x30, -63
    blt x0, x30, end
    
    #if any input values exceed the expected number of bits
    srl x30, x8, x5
    srl x30, x30, x4
    srli x30, x30, 1
    beq x30, x0, end
    srl x30, x9, x5
    srl x30, x30, x4
    srli x30, x30, 1
    beq x30, x0, end
    
    

    # Jump to fp64add function
    jal x1, fp64add

    # Store the sum result
    sd x11, 0(x10)         # Store sum result at 0x10000200 + offset
    addi x10, x10, 8       # Increment output pointer by 8 bytes

    # Jumpto fp64mul routine
    jal x1, fp64mul

    # Store the product result
    sd x11, 0(x10)         # Storing product result at 0x10000200 + offset
    addi x10, x10, 8       # Increment output pointer by 8 bytes

    # Moving to next pair of inputs
    addi x7, x7, 16        # Increment input pointer by 16 bytes (two dwords)
    addi x6, x6, -1        # Decrement the pair count

    # Unconditional jump to "loop"
    jal x0, loop

#Floating-point addition(fp64add)
#x8 = input11, x9 = input12
fp64add:
    # Extract the sign, exponent, and mantissa of input11 (x8)
    srl x12, x8, x5            #exponent of input11 (x12)
    andi x12, x12, 0x7FF       # Mask to get 11-bit exponent
    
    addi x29, x4, 1            #number of bits of sign+exponent
    sll x13, x8, x29           #remove exponent
    srl x13, x13, x29          #52-bit mantissa of input11
    add x30, x4, x5            #number of bits excluding sign
    srl x14, x8, x30            # Get sign of input11

    # Extract the sign, exponent, and mantissa of input12 (x9)
    srl x15, x9, x5            #exponent of input12 (x15)
    andi x15, x15, 0x7FF       # Mask to get 11-bit exponent
    sll x16, x9, x29           #remove exponent
    srl x16, x16, x29          #52-bit mantissa of input12
    srl x17, x9, x30            #Get sign of input12
    
    #adding the "1." in the start of the mantissas x13, x16
    addi x28, x0, 1
    sll x28, x28, x5
    or x13, x13, x28
    or x16, x16, x28 
    
    # Align the exponents by shifting the mantissa of the smaller exponent number
    bge x12, x15, skip_align   # If input11 exponent >= input12 exponent, skip alignment

    sub x18, x15, x12          # Difference in exponents (x18)
    #extracting the guardbit
    slli x20, x13, 1
    srl x20, x20, x18          
    slli x20, x20, 63
    srli x20, x20, 63
    andi x20, x20, 0x001
    
    srl x13, x13, x18          # Shift mantissa of input11 to align exponents
    add x13, x13, x20          #adding the rounding bit
    
    add x27, x0, x17            #exponent of input12 determines the signbit
    addi x12, x15, 0           # Set exponent of result to the larger exponent
    jal x0, check

skip_align:
    
    sub x18, x12, x15          # Difference in exponents (if input12 > input11)
    slli x20, x16, 1
    srl x20, x20, x18          
    slli x20, x20, 63
    srli x20, x20, 63
    andi x20, x20, 0x001

    srl x16, x16, x18          # Shift mantissa of input12 to align exponents
    add x16, x16, x20
    add x27, x0, x14

check:
    # Add/Subtract the mantissas based on signs
    xor x18, x14, x17          # Check if the signs are different
    beq x18, x0, add_mantissas # If signs are the same, add mantissas
    sub x19, x13, x16          # If signs are different, subtract mantissas
    jal x0, normalize

add_mantissas:
    add x19, x13, x16          # Add mantissas if signs are the same
normalize:
    # Normalize the result if necessary
    srl x20, x19, x5           # Check if the result needs normalization (carry in mantissa)
    srli x20, x20, 1
    bne x20, x0, normalization_shift_r
    beq x19, x0, jump        #if mantissa is 0, complete value is zero
    srl x20, x19, x5
    beq x20, x0, normalization_shift_l
    
    # Combine sign, exponent, and mantissa back into a single floating-point number
    sll x27, x27, x30     #resultant signbit holder
    sll x12, x12, x5           # Shift the exponent back into place
    sll x19, x19, x29
    srl x19, x19, x29
    or x11, x19, x12           # Combine the result
    or x11, x11, x27
    jalr x0, x1, 0
jump:
    addi x11, x19, 0
    jalr x0, x1, 0             # Return to caller

normalization_shift_r:
    addi x12, x12, 1           # Increment the exponent for normalization
    slli x20, x19, 63
    srli x20, x20, 63
    andi x20, x20, 0x001
    srli x19, x19, 1            # Right shift mantissa to normalize
    add x19, x19, x20          #adding round bit after each normalize
    jal x0, normalize
    
normalization_shift_l:
    addi x12, x12, -1
    slli x19, x19, 1
    jal x0, normalize


# Floating-point multiplication function (fp64mul)
#x8 = input11, x9 = input12
fp64mul:
    addi x24, x1, 0
    # Jump to dmult functionto perform multiplication
    jal x1, dmult
    addi x1, x24, 0 
    jalr x0, x1, 0             # Return to caller

# dmultto perform <8,23>/<11,52> precision multiplication
dmult:
    # Extract the sign, exponent, and mantissa of both numbers
    srl x12, x8, x5            # Get exponent of input11 (x12)
    andi x12, x12, 0x7FF       # Mask to get 11-bit exponent
    
    addi x29, x4, 1
    sll x13, x8, x29           # Shift mantissa to remove exponent
    srl x13, x13, x29          # Get 52-bit mantissa of input11
    add x30, x4, x5
    srl x14, x8, x30            # Get sign of input11

    # Extract the sign, exponent, and mantissa of input12 (x9)
    srl x15, x9, x5            # Get exponent of input12 (x15)
    andi x15, x15, 0x7FF       # Mask to get 11-bit exponent
    sll x16, x9, x29           # Shift mantissa to remove exponent
    srl x16, x16, x29          # Get 52-bit mantissa of input12
    srl x17, x9, x30            # Get sign of input12
    
    #adding "1." before mantissa
    addi x28, x0, 1
    sll x28, x28, x5
    or x13, x13, x28
    or x16, x16, x28
    
    xor x27, x14, x17
    sll x27, x27, x30        #collected resultant signbit
    
    add x12, x12, x15        #added exponent
    
    
    
    # Initialize result registe of the product
    addi x19, x0, 0                  # Low part of the result (initially 0)    
    #slli x19, x19, 1
    # Manual bitwise multiplication (simulating multiplication)
    addi x22, x0, -1                 # Loop counter for the 53 bits of mantissa+significant
    
    #bias calculation of exponent
    addi x12, x12, -1023
    addi x18, x4, -8
    bne x18, x0, multiply_loop
    addi x12, x12, 1023
    addi x12, x12, -127

    
multiply_loop:
    andi x23, x16, 0x001           # Test the least significant bit of mantissa2 (x16)
    
    slli x21, x19, 63
    srli x21, x21, 63
    andi x21, x21, 0x001
    
    beq x23, x0, skip_add      # If the bit is 0, skip addition

    srli x19, x19, 1
    add x19, x19, x13          # Add mantissa1 to the low part of the result
    slli x19, x19, 1

skip_add:
    srli x19, x19, 1
    add x19, x19, x0    
    # Shift mantissa2 (x16) right by 1 to check the next bit in the next loop iteration
    srli x16, x16, 1

    # Decrement the loop counter
    addi x22, x22, 1

    # Continue the loop for all 52 bits
    bne x22, x5, multiply_loop
    
    add x19, x19, x21        #rounding bit added to resultant(mantissa_significant)
    
normalize_check:
    srl x20, x19, x5           # Check if normalization is needed (overflow in the mantissa)
    srli x20, x20, 1
    bne x20, x0, norm_mult_r
    beq x19, x0, jump
    srl x20, x19, x5
    beq x20, x0, norm_mult_l
    
    # Combine sign, exponent, and mantissa back into a single floating-point number
    sll x12, x12, x5           # Shift the exponent back into place
    sll x19, x19, x29
    srl x19, x19, x29
    or x11, x19, x12           # Combine the result
    or x11, x11, x27
    jalr x0, x1, 0             # Return to caller

norm_mult_r:
    addi x12, x12, 1           # Increment exponent for normalization
    slli x20, x19, 63
    srli x20, x20, 63
    andi x20, x20, 0x001
    srli x19, x19, 1            # Right shift mantissa to normalize
    add x19, x19, x20
    
    jal x0, normalize_check
    
norm_mult_l:
    addi x12, x12, -1
    slli x19, x19, 1
    jal x0, normalize_check
    
end:
    addi x0, x0, 0
    #jal x0, end
