section .data
; DO NOT CHANGE
MetersPerHour DQ 1000.0
MetersPerSecond DQ 3600.0


section .text
bits 64
default rel

global calculate_acceleration
;xmm0 - 1st Parameter
;Represents Initial Velocity

;xmm1 - 2nd Parameter
;Represents Final Velocity

;xmm2 - 3rd Parameter
;Represents Time

;RAX - Return Value
;USE RAX TO RETURN
calculate_acceleration: 
    
    VSUBSD xmm0, xmm1, xmm0
    MULSD xmm0, [MetersPerHour]
    DIVSD xmm0, [MetersPerSecond]
    DIVSD xmm0, xmm2
    
    CVTSD2SI RAX, xmm0
   
    ret
