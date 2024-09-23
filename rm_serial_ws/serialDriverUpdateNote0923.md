# serial_driver包的结构更改记录

- 时间：2024年9月23日. 第三次组会过后。

## 1. 给原本的test_serial_driver和txt_serial_driver包添加了注释
- test和txt_serial_driver的.hpp和.cpp文件中，添加了注释，标注了两个文件相同与不同的include和函数。

## 2. 创建了新的serial_driver_ws包
- serial_driver_ws包当前的结构：
    ```
    serial_driver_ws
    ├── include
    │   ├── serial_driver_base.hpp
    │   ├── serial_driver_lower.hpp
    │   └── serial_driver_upper.hpp
    ├── serialDriverUpdateNote0923.md
    └── src
        ├── serial_driver_base.cpp
        ├── serial_driver_lower.cpp
        └── serial_driver_upper.cpp
    ```
- 继承：
    - 基类：SerialDriverBase，衍生类：SerialDriverUpper(上位机)和SerialDriverLower(下位机)
        - 原test与txt_serial_driver的声明与定义中，共同include的头文件，改为在基类中include；各自include的头文件，在Upper或者Lower当中include。
        - 原test与txt_serial_driver的构造器和解构器，写在了Upper和Lower里；基类的构造器和解构器为空，并且也不会被调用。
        - 原test与txt_serial_driver中，除了构造器和解构器，还有三种函数：
            1. 两个文件中定义完全相同的函数
                - getParams()
                - reopenPort()
            2. 两个文件中函数名相同但是定义不同的函数
                - sendData()
                - receiveData()
            3. 函数名仅存在于一个文件中的函数（只有txt_serial_driver，也就是NUC与上位机通信的程序中有）
                - setParams()
                - resetTracker() 
            - 对于第1种函数，definition写在了基类SerialDriverBase里；另外两种都各自写在Upper和Lower里。
- 写了SerialDriverBase/Upper/Lower的声明(.hpp)和定义(.cpp)

## 3. 待办：写其他的包和文件；更改路径
- serial_driver_ws下应该增加其他的包。参考原txt和test_serial_driver包的结构：
    - txt_serial_driver
    ```
    txt_serial_driver
    ├── CMakeLists.txt
    ├── config
    │   └── serial_driver.yaml
    ├── docs
    │   └── rm_vision.svg
    ├── include
    │   └── txt_serial_driver
    │       ├── crc.hpp
    │       ├── packet.hpp
    │       └── txt_serial_driver.hpp
    ├── launch
    │   ├── __pycache__
    │   │   └── serial_driver.launch.cpython-310.pyc
    │   └── serial_driver.launch.py
    ├── LICENSE
    ├── package.xml
    ├── README.md
    └── src
        ├── crc.cpp
        └── txt_serial_driver.cpp
    ```
    - test_serial_driver
    ```
    test_serial_driver
    ├── CMakeLists.txt
    ├── config
    │   └── serial_driver.yaml
    ├── include
    │   └── test_serial_driver
    │       ├── crc.hpp
    │       ├── packet.hpp
    │       └── test_serial_driver.hpp
    ├── launch
    │   └── serial_driver.launch.py
    ├── LICENSE
    ├── package.xml
    ├── README.md
    └── src
        ├── crc.cpp
        └── test_serial_driver.cpp
    ```

- 原txt和test_serial_driver中include的一些东西的路径，在新的类里需要进行更改