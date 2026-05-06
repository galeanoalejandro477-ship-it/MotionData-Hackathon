
MotionData: Sistema de Análisis de Vibración e ImpactoEquipo de Hackathon - Ingeniería Electrónica & Ingeniería de Datos  

1. Problema
Los sensores de movimiento (IMU) generan señales con alto contenido de ruido debido a vibraciones ambientales y parásitos eléctricos. Esto dificulta la detección precisa de eventos críticos como golpes o caídas. Nuestro objetivo es implementar un flujo de procesamiento que limpie la señal y detecte eventos automáticamente.

2. Solución y Hardware
Hemos diseñado un sistema híbrido que utiliza: 
MPU6050: Sensor inercial que mide aceleración lineal (vía protocolo I2C).  
HC-SR04: Sensor de ultrasonido para validar proximidad y evitar falsos positivos.  
LED de Alerta: Indicador físico de eventos detectados (Bonus de Alerta Automática).  

3. Arquitectura del Proyecto
Adquisición: El Arduino lee los registros del MPU6050 y calcula la distancia con el ultrasonido.  
Comunicación: Los datos se envían por puerto Serial a 115200 baudios.  
Procesamiento (Python): Se aplica un Filtro de Promedio Móvil para suavizar la señal y eliminar el ruido.  
Clasificación: Si la aceleración filtrada supera un umbral de seguridad, se registra un "Evento de Impacto".  

4. Cómo ejecutarlo
Cargar el código de la carpeta /Hardware en el Arduino.  
Conectar el Arduino al PC.
Ejecutar el script de la carpeta /Software para visualizar la señal filtrada en tiempo real. 
