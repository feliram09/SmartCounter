package com.mycompany.interfaztemperatura;
import java.util.ArrayList;

public class Historial {
    private ArrayList<Deteccion> historial;

    public Historial() {
        historial = new ArrayList<>();
    }

    public void agregar(Deteccion d) {
        historial.add(d);
    }

    public int total() {
        if (historial.isEmpty()) return 0;
        return historial.get(historial.size() - 1).getConteo();
    }

    public int maximo() {
        if (historial.isEmpty()) return 0;
        int mayor = historial.get(0).getConteo();
        for (Deteccion d : historial) {
            if (d.getConteo() > mayor) {
                mayor = d.getConteo();
            }
        }
        return mayor;
    }

    public ArrayList<Deteccion> getLista() {
        return historial;
    }

    public void resetear() {
        historial.clear();
    }
}