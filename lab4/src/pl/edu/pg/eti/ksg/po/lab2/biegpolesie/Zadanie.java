package pl.edu.pg.eti.ksg.po.lab2.biegpolesie;

import java.util.LinkedHashSet;
import java.util.Set;

/**
 * Route element which is a task from a given field of science. A participant
 * stays here until he or she solves the task. Instances are created only
 * through {@link FabrykaElementowTrasy} (package-private constructor).
 */
public class Zadanie implements ElementTrasy {

    private final DziedzinaZadania dziedzina;
    private final Set<Uczestnik> uczestnicy = new LinkedHashSet<>();

    Zadanie(DziedzinaZadania dziedzina) {
        this.dziedzina = dziedzina;
    }

    public DziedzinaZadania getDziedzina() {
        return dziedzina;
    }

    @Override
    public Iterable<Uczestnik> getUczestnicy() {
        return uczestnicy;
    }

    @Override
    public void dodajUczestnika(Uczestnik u) {
        uczestnicy.add(u);
    }

    @Override
    public void usunUczestnika(Uczestnik u) {
        uczestnicy.remove(u);
    }

    @Override
    public int getLiczbaUczestnikowNaTrasie() {
        return uczestnicy.size();
    }
}
