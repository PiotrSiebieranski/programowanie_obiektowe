package pl.edu.pg.eti.ksg.po.lab3;

public interface Transformacja {
    Punkt transformuj(Punkt p);

    Transformacja getTransformacjaOdwrotna()
            throws BrakTransformacjiOdwrotnejException;
}
