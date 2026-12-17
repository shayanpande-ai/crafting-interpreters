package exercises;

public class DebugDemo {

    public static void main(String[] args){

        int a  = 10;
        int b = 20;

        int result = add(a,b);

        System.out.println(result);
    }

    static int add(int a, int b){
        int sum = a + b;

        return sum;
    }
}
