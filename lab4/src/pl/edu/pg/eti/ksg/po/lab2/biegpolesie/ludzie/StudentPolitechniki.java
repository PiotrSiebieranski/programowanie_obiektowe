package pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie;

import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.Czlowiek;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.DziedzinaZadania;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.RodzajTerenu;

/**
 * A student of a technical university. Better at the exact sciences:
 * 50% for physics, 70% for mathematics and computer science. Likes parties.
 */
public class StudentPolitechniki extends Student {

    public StudentPolitechniki(String imie, String nazwisko, Plec plec, String kierunekStudiow) {
        super(imie, nazwisko, plec, kierunekStudiow);
    }

    public boolean lubiImprezy() {
        return true;
    }

    @Override
    public void przedstawSie() {
        wypowiedzSie("Hi! I am " + getImie() + " " + getNazwisko() + ", I study " + getKierunekStudiow()
                + " at the university of technology. Is there a party after the race?");
    }

    @Override
    public boolean rozwiazZadanie(DziedzinaZadania dziedzina) {
        switch(dziedzina)
        {
            case FIZYKA:
                wypowiedzSie("Physics? Thank goodness for those mechanics lectures.");
                return roll(0.5);
            case MATEMATYKA:
                wypowiedzSie("Calculus is my bread and butter.");
                return roll(0.7);
            case INFORMATYKA:
                wypowiedzSie("A bit of code never hurt anyone.");
                return roll(0.7);
            default:
                return super.rozwiazZadanie(dziedzina);
        }
    }
}
