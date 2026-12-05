package pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie;

import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.Czlowiek;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.DziedzinaZadania;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.RodzajTerenu;

/**
 * A student of the Faculty of Architecture. Art is as easy for him or her
 * as mathematics and computer science (70%).
 */
public class StudentWArch extends StudentPolitechniki {

    public StudentWArch(String imie, String nazwisko, Plec plec, String kierunekStudiow) {
        super(imie, nazwisko, plec, kierunekStudiow);
    }

    @Override
    public boolean rozwiazZadanie(DziedzinaZadania dziedzina) {
        if(DziedzinaZadania.SZTUKA.equals(dziedzina))
        {
            wypowiedzSie("Finally something with proportions and a sense of style!");
            return roll(0.7);
        }
        return super.rozwiazZadanie(dziedzina);
    }
}
