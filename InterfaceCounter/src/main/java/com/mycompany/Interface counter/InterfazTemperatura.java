package com.mycompany.interfaztemperatura;

/**
 * @author Felipe Ramirez
 * SmartCounter — Contador de personas con Arduino + Java
 *
 * Flujo:
 * HC-SR04 detecta persona
 *          │
 *   Arduino cuenta + LEDs
 *          │
 *   Envía dato por Serial
 *          │
 *   Java muestra en GUI
 *          │
 *   Guarda historial
 */
public class InterfazTemperatura {

    public static void main(String[] args) {
        java.awt.EventQueue.invokeLater(() -> {
            new VentanaPrincipal().setVisible(true);
        });
    }
}