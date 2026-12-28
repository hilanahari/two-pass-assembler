mcro bump
inc @r1
mov @r1,TOTAL
endmcro
.extern PRINT
.entry MAIN
MAIN: mov 5,@r1
bump
jsr PRINT
stop
TOTAL: .data 0
