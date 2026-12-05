package pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie;

import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.Czlowiek;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.DziedzinaZadania;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.RodzajTerenu;

/**
 * A student. Thanks to general knowledge has twice the chance of an ordinary
 * human (20%) to solve any task.
 */
public class Student extends Czlowiek {

    private final String kierunekStudiow;

    public Student(String imie, String nazwisko, Plec plec, String kierunekStudiow) {
        super(imie, nazwisko, plec);
        this.kierunekStudiow = kierunekStudiow;
    }

    public String getKierunekStudiow() {
        return kierunekStudiow;
    }

    @Override
    public void przedstawSie() {
        wypowiedzSie("Hi! I am " + getImie() + " " + getNazwisko() + ". I study " + kierunekStudiow + ".");
    }

    @Override
    public boolean rozwiazZadanie(DziedzinaZadania dziedzina) {
        switch(dziedzina)
        {
            case MATEMATYKA:
                wypowiedzSie("I remember something about this from the first-year exam.");
                break;
            case FIZYKA:
                wypowiedzSie("I read a popular science book about it once.");
                break;
            case INFORMATYKA:
                wypowiedzSie("I think I saw this on a forum.");
                break;
            case SZTUKA:
                wypowiedzSie("I visited a museum last semester. That should be enough.");
                break;
            case NAUKI_LESNE:
                wypowiedzSie("Does a documentary about forests count as preparation?");
                break;
            default:
                wypowiedzSie("Let me think about it...");
                break;
        }
        return roll(0.20);
    }
}
