package pl.edu.pg.eti.ksg.po.lab3;

public class Obrot implements Transformacja {

    private final double alpha;

    public Obrot(double alpha) {
        this.alpha = alpha;
    }

    @Override
    public Transformacja getTransformacjaOdwrotna() {
        return new Obrot(-alpha);
    }

    @Override
    public Punkt transformuj(Punkt p) {
        double cos = Math.cos(alpha);
        double sin = Math.sin(alpha);
        return new Punkt(
                p.getX() * cos - p.getY() * sin,
                p.getX() * sin + p.getY() * cos);
    }

    public double getAlpha() {
        return alpha;
    }

    @Override
    public String toString() {
        return "Rotation by " + alpha + " rad";
    }
}
