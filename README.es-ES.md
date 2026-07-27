# RM2025_CUHKsz_auto_sentry_ws

Algoritmo de la computadora superior para el centinela automático de la temporada Robomaster 2025 del equipo Guoganglong de la Universidad China de Hong Kong (Shenzhen).

Durante el proceso de desarrollo, cada persona debe crear primero su propia rama (branch) y fusionarla en la rama main después de que la funcionalidad haya sido verificada.

Instrucción para iniciar rm_serial_ext:
```bash
ros2 launch rm_serial_ext serial_driver.launch.py
```

Fijar los puertos seriales ttyACM0, ttyACM1:
```bash
udevadm info /dev/ttyACM0
udevadm info /dev/ttyACM1
// Recordar la información de kernels de la primera línea, por ejemplo "1-4:1.0"
cd /etc/udev/rules.d
sudo gedit rm_serial.rules   // Requiere permisos
// Ingresar:
ACTION=="add",KERNELS=="1-4:1.0",SUBSYSTEMS=="usb",MODE:="0777",SYMLINK+="up_serial"
ACTION=="add",KERNELS=="1-1:1.0",SUBSYSTEMS=="usb",MODE:="0777",SYMLINK+="down_serial"

down_serial es el cable negro conectado al puerto azul, ttyACM1
up_serial es el puerto de abajo, ttyACM0, conectar primero

// Desconectar USB e ingresar:
sudo service udev reload
sudo service udev restart

```
```bash
colcon build --symlink-install

sudo chmod 777 /dev/ttyACM0
sudo chmod 777 /dev/ttyACM1

```
