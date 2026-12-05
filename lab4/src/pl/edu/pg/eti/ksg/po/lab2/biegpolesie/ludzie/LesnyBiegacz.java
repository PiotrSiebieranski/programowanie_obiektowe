package pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie;

import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.Czlowiek;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.DziedzinaZadania;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.RodzajTerenu;

/**
 * A forest runner. In the high and low forest moves like an ordinary human on
 * a road and on a path, and is faster than an ordinary human on roads and paths.
 */
public class LesnyBiegacz extends Czlowiek {

    public LesnyBiegacz(String imie, String nazwisko, Plec plec) {
        super(imie, nazwisko, plec);
    }

    @Override
    public void przedstawSie() {
        wypowiedzSie("Hello! I am " + getImie() + " " + getNazwisko() + ". The forest is my home.");
    }

    @Override
    public double predkoscPoruszaniaSie(RodzajTerenu rodzajTerenu) {
        switch(rodzajTerenu)
        {
            case WYSOKI_LAS:
                wypowiedzSie("Open forest floor - like a road for me.");
                return humorIUwarunkowaniaOsobiste.nextDouble()*0.2 + 0.8; //From 0.8 to 1.0
            case NISKI_LAS:
                wypowiedzSie("Branches? Just a nice path for me.");
                return humorIUwarunkowaniaOsobiste.nextDouble()*0.2 + 0.6; //From 0.6 to 0.8
            case DROGA:
            case SCIEZKA:
                wypowiedzSie("Easy ground, time to speed up!");
                return Math.min(1.0, super.predkoscPoruszaniaSie(rodzajTerenu) * 1.15);
            default:
                return super.predkoscPoruszaniaSie(rodzajTerenu);
        }
    }
}
