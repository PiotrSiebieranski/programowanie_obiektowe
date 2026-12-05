package pl.edu.pg.eti.ksg.po.lab2.biegpolesie;

import java.io.PrintStream;
import java.util.Random;

/**
 *
 * @author TB
 */
public abstract class Robot implements Uczestnik {

    private final String model;
    private final int numerSeryjny;
    protected final Random czynnikiLosowe = new Random();
    
    private PrintStream mediumKomunikacyjne;
    

    public Robot(String model, int numerSeryjny) {
        this.model = model;
        this.numerSeryjny = numerSeryjny;
    }
    
    
    @Override
    public void mowDo(PrintStream ps) {
        mediumKomunikacyjne = ps;
    }
    
    
    public final String identyfikuj()
    {
        return model+" nr "+numerSeryjny;
    }
    
    protected void komunikuj(String komunikat)
    {
        mediumKomunikacyjne.print(identyfikuj()+" komunikuje: ");
        mediumKomunikacyjne.println(komunikat);
    }

    @Override
    public String toString() {
        return identyfikuj();
    }

    /**
     * A robot that cannot solve a task simply guesses - 5% chance of success.
     * @return true if the random guess was correct
     */
    protected boolean guess() {
        return czynnikiLosowe.nextDouble() < 0.05;
    }
}
