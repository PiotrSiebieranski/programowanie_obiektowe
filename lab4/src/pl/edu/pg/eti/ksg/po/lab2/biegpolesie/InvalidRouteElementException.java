package pl.edu.pg.eti.ksg.po.lab2.biegpolesie;

/**
 * Thrown when a text cannot be converted into a route element.
 */
public class InvalidRouteElementException extends Exception {

    private final String text;

    public InvalidRouteElementException(String text) {
        super("Cannot create a route element from: \"" + text + "\"");
        this.text = text;
    }

    public String getText() {
        return text;
    }
}
