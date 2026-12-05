package pl.edu.pg.eti.ksg.po.lab3;

public class ZlozenieTransformacji implements Transformacja {

    private final Transformacja[] transformacje;

    public ZlozenieTransformacji(Transformacja... transformacje) {
        this.transformacje = new Transformacja[transformacje.length];
        for (int i = 0; i < transformacje.length; i++) {
            this.transformacje[i] = transformacje[i];
        }
    }

    @Override
    public Punkt transformuj(Punkt p) {
        Punkt result = p;
        for (int i = 0; i < transformacje.length; i++) {
            result = transformacje[i].transformuj(result);
        }
        return result;
    }

    @Override
    public Transformacja getTransformacjaOdwrotna()
            throws BrakTransformacjiOdwrotnejException {
        Transformacja[] inverse = new Transformacja[transformacje.length];
        for (int i = 0; i < transformacje.length; i++) {
            inverse[transformacje.length - 1 - i] =
                    transformacje[i].getTransformacjaOdwrotna();
        }
        return new ZlozenieTransformacji(inverse);
    }

    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder("Composition of: ");
        for (int i = 0; i < transformacje.length; i++) {
            if (i > 0) {
                sb.append(" -> ");
            }
            sb.append(transformacje[i]);
        }
        return sb.toString();
    }
}
