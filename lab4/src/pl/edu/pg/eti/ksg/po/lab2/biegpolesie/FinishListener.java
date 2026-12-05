package pl.edu.pg.eti.ksg.po.lab2.biegpolesie;

/**
 * Listener of the "participant reached the finish line" event.
 */
@FunctionalInterface
public interface FinishListener {
    /**
     * @param u participant who has just reached the finish line
     * @param place place taken by the participant (1 = winner)
     */
    void participantFinished(Uczestnik u, int place);
}
