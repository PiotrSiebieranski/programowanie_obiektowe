package pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie;

import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.Czlowiek;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.DziedzinaZadania;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.RodzajTerenu;

/**
 * A WETI student who is also a graduate of a forestry technical school.
 * Knows forestry (80%) and moves better through the low forest.
 */
public class StudentWETIOrazLesnik extends StudentWETI {

    public StudentWETIOrazLesnik(String imie, String nazwisko, Plec plec, String kierunekStudiow) {
        super(imie, nazwisko, plec, kierunekStudiow);
    }

    @Override
    public double predkoscPoruszaniaSie(RodzajTerenu rodzajTerenu) {
        if(RodzajTerenu.NISKI_LAS.equals(rodzajTerenu))
        {
            wypowiedzSie("Young spruce thicket - I know how to go around this, forestry school paid off.");
            return humorIUwarunkowaniaOsobiste.nextDouble()*0.2 + 0.4; //From 0.4 to 0.6
        }
        return super.predkoscPoruszaniaSie(rodzajTerenu);
    }

    @Override
    public boolean rozwiazZadanie(DziedzinaZadania dziedzina) {
        if(DziedzinaZadania.NAUKI_LESNE.equals(dziedzina))
        {
            wypowiedzSie("This is a simple one - I can tell the species by the bark.");
            return roll(0.8);
        }
        return super.rozwiazZadanie(dziedzina);
    }
}
