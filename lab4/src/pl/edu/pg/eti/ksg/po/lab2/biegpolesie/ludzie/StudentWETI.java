package pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie;

import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.Czlowiek;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.DziedzinaZadania;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.RodzajTerenu;

/**
 * A student of the Faculty of Electronics, Telecommunications and Informatics.
 * Almost never fails a computer science task (98%).
 */
public class StudentWETI extends StudentPolitechniki {

    public StudentWETI(String imie, String nazwisko, Plec plec, String kierunekStudiow) {
        super(imie, nazwisko, plec, kierunekStudiow);
    }

    @Override
    public boolean rozwiazZadanie(DziedzinaZadania dziedzina) {
        if(DziedzinaZadania.INFORMATYKA.equals(dziedzina))
        {
            wypowiedzSie("Please. I debug this kind of thing before breakfast.");
            return roll(0.98);
        }
        return super.rozwiazZadanie(dziedzina);
    }
}
