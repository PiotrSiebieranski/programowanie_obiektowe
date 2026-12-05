package pl.edu.pg.eti.ksg.po.lab2.biegpolesie;

import java.util.Locale;

/**
 * Factory of route elements. Constructors of {@link Teren} and {@link Zadanie}
 * are package-private, so this is the only way to create them from outside
 * of the package.
 */
public final class FabrykaElementowTrasy {

    private FabrykaElementowTrasy() {
    }

    public static ElementTrasy utworzElementTrasy(RodzajTerenu rodzajTerenu) {
        return new Teren(rodzajTerenu);
    }

    public static ElementTrasy utworzElementTrasy(DziedzinaZadania dziedzinaZadania) {
        return new Zadanie(dziedzinaZadania);
    }

    /**
     * Creates a route element from its name, e.g. "DROGA", "niski las" or
     * "Matematyka". The name is matched (ignoring case) first against
     * {@link RodzajTerenu}, then against {@link DziedzinaZadania}.
     *
     * @param text name of the terrain type or the task field
     * @return new route element
     * @throws InvalidRouteElementException if the text matches nothing
     */
    public static ElementTrasy utworzElementTrasy(String text) throws InvalidRouteElementException {
        if (text == null || text.trim().isEmpty()) {
            throw new InvalidRouteElementException(text);
        }

        String normalized = text.trim().toUpperCase(Locale.ROOT).replace(' ', '_').replace('-', '_');

        try {
            return utworzElementTrasy(RodzajTerenu.valueOf(normalized));
        } catch (IllegalArgumentException e) {
            // Not a terrain type - try the task fields below.
        }

        try {
            return utworzElementTrasy(DziedzinaZadania.valueOf(normalized));
        } catch (IllegalArgumentException e) {
            throw new InvalidRouteElementException(text);
        }
    }
}
