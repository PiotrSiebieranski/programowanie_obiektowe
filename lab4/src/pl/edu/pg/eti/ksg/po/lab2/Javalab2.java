package pl.edu.pg.eti.ksg.po.lab2;

import java.io.PrintStream;
import java.util.HashSet;
import java.util.Scanner;
import java.util.Set;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.BiegPoLesie;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.Czlowiek;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.DziedzinaZadania;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.FabrykaElementowTrasy;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.InvalidRouteElementException;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.RodzajTerenu;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.Uczestnik;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie.BagiennyBiegacz;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie.LesnyBiegacz;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie.Student;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie.StudentPolitechniki;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie.StudentWArch;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie.StudentWETI;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.ludzie.StudentWETIOrazLesnik;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.roboty.RobotMobilny;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.roboty.Terminator;
import pl.edu.pg.eti.ksg.po.lab2.biegpolesie.roboty.TerminatorL;

/**
 *
 * @author TB
 */
public class Javalab2 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        
        Set<Uczestnik> uczestnicy = new HashSet<>();
        uczestnicy.add(new BagiennyBiegacz("Krzysztof", "Kowalski", Czlowiek.Plec.MEZCZYZNA));
        uczestnicy.add(new RobotMobilny(1));
        uczestnicy.add(new Terminator(3912));
        uczestnicy.add(new TerminatorL(4001));
        uczestnicy.add(new Student("Alfred", "Archiwista", Czlowiek.Plec.MEZCZYZNA, "Historia"));
        uczestnicy.add(new StudentPolitechniki("Marta", "Mechanik", Czlowiek.Plec.KOBIETA, "Mechanika"));
        uczestnicy.add(new StudentWETI("Edward", "Elektron", Czlowiek.Plec.MEZCZYZNA, "Elektronika"));
        uczestnicy.add(new StudentWArch("Anna", "Akwarela", Czlowiek.Plec.KOBIETA, "Architektura"));
        uczestnicy.add(new StudentWETIOrazLesnik("Apoloniusz", "Gałązka", Czlowiek.Plec.MEZCZYZNA, "Informatyka"));
        uczestnicy.add(new LesnyBiegacz("Leszek", "Leśniak", Czlowiek.Plec.MEZCZYZNA));
        
        Scanner scanner = new Scanner(System.in);

        System.out.println("Witaj w aplikacji Bieg po Lesie. Wybierz bieg: ");
        System.out.println("1. Górki");
        System.out.println("2. Na przełaj z Matematyką");
        System.out.println("3. Bagienny miks naukowy");
        System.out.println("4. Your own run (you type the route)");
        int wybor = scanner.nextInt();
        scanner.nextLine(); //Consume the rest of the line after the number
        
        BiegPoLesie bieg;
        
        switch(wybor)
        {
            default:
                System.out.println("Niezany wybór. Wybieranie opcji nr 1.");
            case 1:
                bieg = gorki(System.out, System.out);
                break;
            case 2:
                bieg = naPrzelajZMatematyka(System.out, System.out);
                break;
            case 3:
                bieg = bagiennyMiks(System.out, System.out);
                break;
            case 4:
                bieg = biegUzytkownika(scanner, System.out, System.out);
                break;
        }
        
        /*
         * Subscription of the finish line event through a public method,
         * using a lambda expression. The commentator is already subscribed
         * inside the BiegPoLesie class.
         */
        bieg.addFinishListener((u, place) ->
                System.out.println("[FINISH LINE CAMERA] " + u + " crossed the line, place " + place));
        
        for(Uczestnik u : uczestnicy)
        {
            bieg.dodajUczestnika(u);
        }
        
        bieg.przeprowadzImpreze();
    }
    
    private static BiegPoLesie gorki(PrintStream mikrofon, PrintStream przestrzenWLesie)
    {
        BiegPoLesie gorki_ = new BiegPoLesie("Górki",mikrofon,przestrzenWLesie);
        
        gorki_.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.DROGA));
        gorki_.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.SCIEZKA));
        gorki_.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.SCIEZKA));
        gorki_.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.NISKI_LAS));
        gorki_.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.BAGNO));
        gorki_.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.FIZYKA));
        gorki_.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.MATEMATYKA));
        gorki_.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.NAUKI_LESNE));
        gorki_.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.WYSOKI_LAS));
        
        return gorki_;
    }

    private static BiegPoLesie naPrzelajZMatematyka(PrintStream mikrofon, PrintStream przestrzenWLesie) {
        BiegPoLesie naPrzelaj = new BiegPoLesie("Na przełaj z matematyką",mikrofon,przestrzenWLesie);
        
        naPrzelaj.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.DROGA));
        naPrzelaj.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.SCIEZKA));
        naPrzelaj.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.NISKI_LAS));
        naPrzelaj.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.MATEMATYKA));
        naPrzelaj.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.NISKI_LAS));
        naPrzelaj.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.MATEMATYKA));
        naPrzelaj.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.NISKI_LAS));
        naPrzelaj.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.MATEMATYKA));
        naPrzelaj.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.WYSOKI_LAS));
        
        return naPrzelaj;
    }

    private static BiegPoLesie bagiennyMiks(PrintStream mikrofon, PrintStream przestrzenWLesie) {
        BiegPoLesie miks = new BiegPoLesie("Bagienny miks naukowy",mikrofon,przestrzenWLesie);
        
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.DROGA));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.SCIEZKA));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.BAGNO));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.MATEMATYKA));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.BAGNO));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.FIZYKA));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.BAGNO));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.INFORMATYKA));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.BAGNO));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.SZTUKA));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.BAGNO));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(DziedzinaZadania.NAUKI_LESNE));
        miks.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(RodzajTerenu.WYSOKI_LAS));
        
        return miks;
    }

    /**
     * Builds a run from a route typed by the user. The route is a list of
     * route element names separated by commas. The user is asked again until
     * the whole route is valid.
     */
    private static BiegPoLesie biegUzytkownika(Scanner scanner, PrintStream mikrofon, PrintStream przestrzenWLesie) {
        System.out.println("Type the route as comma-separated elements.");
        System.out.println("Terrain: " + java.util.Arrays.toString(RodzajTerenu.values()));
        System.out.println("Tasks: " + java.util.Arrays.toString(DziedzinaZadania.values()));
        System.out.println("Example: droga, sciezka, matematyka, niski las, bagno");

        while(true)
        {
            BiegPoLesie bieg = new BiegPoLesie("Your own run", mikrofon, przestrzenWLesie);
            String[] elementy = scanner.nextLine().split(",");
            try
            {
                for(String element : elementy)
                {
                    bieg.dodajElementTrasy(FabrykaElementowTrasy.utworzElementTrasy(element));
                }
                return bieg;
            }
            catch(InvalidRouteElementException e)
            {
                System.out.println("Error: " + e.getMessage());
                System.out.println("Try again:");
            }
        }
    }
    
}
