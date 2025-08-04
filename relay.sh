#!/bin/bash
# Script para activar el relé del ESP32
echo "$(date): Ejecutando relay.sh" >> /var/log/asterisk/relay.log
/usr/bin/curl -X POST http://192.168.4.165/relay/on >> /var/log/asterisk/relay.log 2>&1
echo "$(date): Script completado" >> /var/log/asterisk/relay.log