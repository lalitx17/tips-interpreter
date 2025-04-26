PROGRAM FIBO;
{ Generate the first N Fibonacci numbers }
VAR
  COUNT: INTEGER;
  N: INTEGER;
  A: INTEGER;
  B: INTEGER;
  TEMP: INTEGER;
BEGIN
  WRITE('How many Fibonacci numbers do you want? ');
  READ(N);
  A := 0;
  B := 1;
  COUNT := 0;
  WRITE('The Fibonacci sequence is:');
  WHILE COUNT < N
  BEGIN
    WRITE(A);
    TEMP := B;
    B := A + B;
    A := TEMP;
    COUNT := COUNT + 1
  END;
  WRITE('--- End of sequence ---')
END
