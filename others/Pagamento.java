public interface Pagamento{
    void realizar();
}

public class Deposito implements Pagamento{
    @Override
    public void realizar(){
        System.out.println('Deposito::realizar');
    }

}


public class Transferencia implements Pagamento{
    @Override
    public void realizar(){
        System.out.println('Transferencia::realizar');
    }
}