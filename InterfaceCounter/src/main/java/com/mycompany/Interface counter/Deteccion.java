package com.mycompany.interfaztemperatura;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;

public class Deteccion {
    private int conteo;
    private String fechaHora;

    public Deteccion(int conteo) {
        this.conteo = conteo;
        this.fechaHora = LocalDateTime.now()
            .format(DateTimeFormatter.ofPattern("dd/MM/yyyy HH:mm:ss"));
    }

    public int getConteo() {
        return conteo;
    }

    public String getFechaHora() {
        return fechaHora;
    }
}