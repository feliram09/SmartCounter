// Representa el sensor conectado
package com.mycompany.interfaztemperatura;
public class Sensor {
    private String nombre;
    
    public Sensor(String nombre){
        this.nombre = nombre;
    }
    public String getNombre(){
        return nombre;
    }
}
