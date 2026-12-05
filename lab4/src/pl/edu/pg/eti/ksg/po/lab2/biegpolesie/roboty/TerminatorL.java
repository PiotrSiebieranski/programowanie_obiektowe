package pl.edu.pg.eti.ksg.po.lab2.biegpolesie.roboty;

import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.DziedzinaZadania;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.Robot;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.RodzajTerenu;

/**
 * T-101L series robot, designed to assist foresters. Better than T-101 in the
 * low forest, solves forestry tasks with 60% probability.
 */
public class TerminatorL extends Terminator {

    public TerminatorL(int numerSeryjny) {
        super("Terminator T-101L", numerSeryjny);
    }

    @Override
    public double predkoscPoruszaniaSie(RodzajTerenu rodzajTerenu) {
        if(RodzajTerenu.NISKI_LAS.equals(rodzajTerenu))
        {
            komunikuj("Terrain: " + rodzajTerenu + ". Forestry navigation profile loaded.");
            return czynnikiLosowe.nextDouble()*0.2 + 0.4; //From 0.4 to 0.6
        }
        return super.predkoscPoruszaniaSie(rodzajTerenu);
    }

    @Override
    public boolean rozwiazZadanie(DziedzinaZadania dziedzina) {
        if(DziedzinaZadania.NAUKI_LESNE.equals(dziedzina))
        {
            komunikuj("Task field: " + dziedzina + ". Forestry database loaded.");
            return czynnikiLosowe.nextDouble() < 0.6;
        }
        return super.rozwiazZadanie(dziedzina);
    }
}
