# SCCS
Système embarqué ESP32 de surveillance d'une chambre froide, simulé sur Wokwi : mesure de température et d'humidité, détection d'ouverture de porte, refroidissement simulé, alarmes (LED, buzzer) et affichage LCD. C++ / Arduino avec PlatformIO.
# S.C.C.S. : Smart Cold Chain & Storage Monitoring System

Mini-projet Systèmes Programmables (2GII, ENET'Com Sfax, 2026-2027).

Système embarqué simulé qui surveille une chambre froide avec un ESP32 : il mesure la température de stockage, la température et l'humidité ambiantes et l'état de la porte, commande un refroidissement simulé et signale les situations anormales par des alertes lumineuses et sonores.

## Fonctionnalités
- Température de stockage (DS18B20) et ambiance (DHT22)
- Détection de porte ouverte trop longtemps
- Refroidissement simulé avec hystérésis
- Alarme (LED rouge + buzzer)
- Affichage LCD 16x2 I2C
- Machine à états non bloquante (millis(), sans delay())

## Technologies
ESP32, framework Arduino, C++, PlatformIO, Wokwi.

## Structure
- `src/` : main.cpp, sensors, controller, alarm, display
- `include/` : fichiers d'en-tête et config.h
- `platformio.ini` : configuration du projet
- `diagram.json`, `wokwi.toml` : circuit et configuration de la simulation

## Simulation
Lien Wokwi : [à insérer]

Simulation pédagogique : ce n'est pas un dispositif de sécurité utilisable dans une installation réelle.
