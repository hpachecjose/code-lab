using System;

public int calculator(int x, ref int y, ref int z){
    x = x + 10;
    y = y + 10;
    z = z + 10;
    Console.WriteLine(x + ""+y+""+z);
    return y;

}

public static void Main(string[] args){
    int a = 4;
    int b = 3;
    int c = 2;

    Program p = new Program();
    p.calculator(a, ref b, ref c);

    Console.WriteLine(a + "-"+b+"-"+c);
}