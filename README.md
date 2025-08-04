# Sistema de Control de Portón Telefónico

Sistema completo para controlar un portón mediante llamadas telefónicas usando Asterisk/Issabel y ESP32.

## 🚀 Características

- ✅ Control por llamada telefónica (marca 123)
- ✅ Autenticación con PIN de 3 dígitos
- ✅ Mensajes de voz en español
- ✅ Máximo 3 intentos por llamada
- ✅ Activación de relé vía WiFi (ESP32)
- ✅ Sistema de logging completo
- ✅ Interfaz optimizada para usuarios

## 📋 Componentes

### Hardware
- **Servidor Issabel/Asterisk** - Manejo de llamadas
- **ESP32** - Control del relé vía WiFi
- **Módulo relé** - Activación física del portón
- **Teléfono/Softphone** - Para realizar llamadas

### Software
- **Issabel/Asterisk** - PBX para manejo de llamadas
- **Arduino IDE** - Programación del ESP32
- **MicroSIP** - Cliente SIP para pruebas

## 🔧 Instalación

### 1. Configuración de Asterisk

Copiar el archivo `extensions_custom.conf` a `/etc/asterisk/`

### 2. Programación del ESP32

Subir el código `esp32_relay.ino` al ESP32 usando Arduino IDE.

### 3. Conexiones del relé

```
ESP32 GPIO16  →  IN (señal del relé)
ESP32 VCC     →  VCC (alimentación del relé)
ESP32 GND     →  GND (tierra del relé)
```

## 📞 Uso

1. **Llamar al 123** desde cualquier teléfono
2. **Escuchar** "código de acceso" + beep
3. **Ingresar PIN** (por defecto: 100)
4. **Confirmación**: "PIN número aceptado" + activación del relé

## 🔐 Configuración

### Cambiar PIN
Modificar en `extensions_custom.conf`:
```
GotoIf($["${codigo}" = "TU_NUEVO_PIN"]?correcto:incorrecto)
```

### Cambiar tiempo del relé
Modificar en `esp32_relay.ino`:
```cpp
#define RELAY_TIME 2000  // milisegundos
```

### Cambiar IP del ESP32
Modificar en `extensions_custom.conf`:
```
System(/usr/bin/curl -X POST http://TU_IP:80/relay/on)
```

## 📊 Sistema de Logging

Los accesos se registran en: `/var/log/asterisk/porton_log.txt`

### Ver logs:
```bash
# Ver todo el log
cat /var/log/asterisk/porton_log.txt

# Ver últimas entradas
tail -10 /var/log/asterisk/porton_log.txt

# Ver en tiempo real
tail -f /var/log/asterisk/porton_log.txt

# Solo accesos correctos
grep "ACCESO_CORRECTO" /var/log/asterisk/porton_log.txt
```

## 🛠️ Solución de Problemas

### El relé no se activa
1. Verificar conexiones físicas
2. Comprobar IP del ESP32
3. Revisar Monitor Serie del Arduino IDE

### No se escuchan los mensajes de voz
1. Verificar archivos de audio en `/var/lib/asterisk/sounds/es/`
2. Recargar dialplan: `asterisk -rx "dialplan reload"`

### Problemas de conectividad
1. Verificar que ESP32 esté en la misma red
2. Hacer ping a la IP del ESP32
3. Probar curl manualmente

## 📝 Formato del Log

```
FECHA | HORA | NUMERO | CODIGO | RESULTADO | INTENTOS
2024-08-04 | 14:30:15 | 1001 | 100 | ACCESO_CORRECTO | 1
2024-08-04 | 14:35:22 | 1002 | 999 | ACCESO_DENEGADO | 3
```

## 🤝 Contribuciones

¡Las contribuciones son bienvenidas! Por favor:

1. Fork el proyecto
2. Crea una rama para tu feature
3. Commit tus cambios
4. Push a la rama
5. Abre un Pull Request

## 📄 Licencia

Este proyecto está bajo la Licencia MIT - ver el archivo [LICENSE](LICENSE) para detalles.

## 👨‍💻 Autor

Desarrollado con ❤️ para automatización del hogar.

---

⭐ ¡Si te gusta este proyecto, dale una estrella en GitHub!