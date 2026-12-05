package pl.edu.pg.eti.ksg.po.lab2.biegpolesie.roboty;

import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.DziedzinaZadania;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.Robot;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.RodzajTerenu;

/**
 * T-101 series robot. Slightly better than a human at moving through terrain,
 * solves exact science tasks with 100% accuracy, guesses art and forestry.
 */
public class Terminator extends Robot {

    public Terminator(int numerSeryjny) {
        this("Terminator T-101", numerSeryjny);
    }

    protected Terminator(String model, int numerSeryjny) {
        super(model, numerSeryjny);
    }

    @Override
    public double predkoscPoruszaniaSie(RodzajTerenu rodzajTerenu) {
        switch(rodzajTerenu)
        {
            case DROGA:
                komunikuj("Terrain: " + rodzajTerenu + ". Hydraulics at full power.");
                return czynnikiLosowe.nextDouble()*0.15 + 0.85; //From 0.85 to 1.0
            case SCIEZKA:
                komunikuj("Terrain: " + rodzajTerenu + ". Following the optimal trajectory.");
                return czynnikiLosowe.nextDouble()*0.2 + 0.7; //From 0.7 to 0.9
            case WYSOKI_LAS:
                komunikuj("Terrain: " + rodzajTerenu + ". Obstacles detected, avoiding.");
                return czynnikiLosowe.nextDouble()*0.2 + 0.5; //From 0.5 to 0.7
            case NISKI_LAS:
                komunikuj("Terrain: " + rodzajTerenu + ". Vegetation density high. Slowing down.");
                return czynnikiLosowe.nextDouble()*0.2 + 0.3; //From 0.3 to 0.5
            case BAGNO:
            default:
                komunikuj("Terrain: " + rodzajTerenu + ". I will be back.");
                return czynnikiLosowe.nextDouble()*0.25 + 0.05; //From 0.05 to 0.3
        }
    }

    @Override
    public boolean rozwiazZadanie(DziedzinaZadania dziedzina) {
        switch(dziedzina)
        {
            case MATEMATYKA:
            case FIZYKA:
            case INFORMATYKA:
                komunikuj("Task field: " + dziedzina + ". Computation complete. Solution found.");
                return true;
            case SZTUKA:
                komunikuj("Task field: " + dziedzina + ". Aesthetic module missing. Selecting a random answer.");
                return guess();
            case NAUKI_LESNE:
            default:
                komunikuj("Task field: " + dziedzina + ". Insufficient data. Selecting a random answer.");
                return guess();
        }
    }
}
