# serial_driver包的结构更改记录
- 时间：
    1. 第一次更改，2024年9月23日. 第三次组会过后。
        - 写了serial_driver的.hpp和.cpp文件
    2. 第二次，2024/9/25
        - 完善了包，增添了依赖关系的文件
        - 根据`USB.h`更改了`packet.hpp`
    3. 第三次，2024/9/26-27
        - 解决了一些编译问题，现在基本能成功编译到`serial_driver_ws`包，并看其中的代码错误。
        - 解决了一些代码错误，主要是依赖的问题。更改了CMakeLists.
        - 目前的问题：`#include<serial_driver/serial_driver.hpp>`找不到包。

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
    - 基类：SerialDriverBase，衍生类：SerialDriverUpper(上C板)和SerialDriverLower(下C板)
        - 原test与txt_serial_driver的声明与定义中，共同include的头文件，改为在基类中include；各自include的头文件，在Upper或者Lower当中include。
        - 原test与txt_serial_driver的构造器和解构器，写在了Upper和Lower里；基类的构造器和解构器为空，并且也不会被调用。
        - 原test与txt_serial_driver中，除了构造器和解构器，还有三种函数：
            1. 两个文件中定义完全相同的函数
                - getParams()
                - reopenPort()
            2. 两个文件中函数名相同但是定义不同的函数
                - sendData()
                - receiveData()
            3. 函数名仅存在于一个文件中的函数（只有txt_serial_driver，也就是NUC与上C板通信的程序中有）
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

## 3. 基本完善了新的包的结构
- 新增文件：
    1. `CMakeLists.txt`
    2. `package.xml`
    3. `config `
        1. `config/serial_driver_lower.yaml`
        2. `config/serial_driver_upper.yaml`
    4. `docs/rm_vision.svg`
    5. `/include`
        1. `crc.hpp`写在了基类`seriaL_driver_base`的`include`里，因为原先两个包里的crc.cpp文件内容是完全一致的。
        2. `packet.hpp`分别写在了两个衍生类`serial_drivere_upper`和lower里，因为它们是不一样的。
- 并且更改了头文件引用中一些错误的路径（一些路径包含原本的包名，改为新的包名）
- 新的结构：
```
serial_driver_ws
│   ├── CMakeLists.txt
│   ├── config
│   │   ├── serial_driver_lower.yaml
│   │   └── serial_driver_upper.yaml
│   ├── docs
│   │   └── rm_vision.svg
│   ├── include
│   │   ├── serial_driver_base
│   │   │   ├── crc.hpp
│   │   │   └── serial_driver_base.hpp
│   │   ├── serial_driver_lower
│   │   │   ├── packet.hpp
│   │   │   └── serial_driver_lower.hpp
│   │   └── serial_driver_upper
│   │       ├── packet.hpp
│   │       └── serial_driver_upper.hpp
│   ├── package.xml
│   └── src
│       ├── serial_driver_base.cpp
│       ├── serial_driver_lower.cpp
│       └── serial_driver_upper.cpp
```

## 4. 更改了上C板、下C板的packet.hpp，增加了遥控器的部分。
- 根据电控组的`USB.h`，更改了上C板、下C板的packet.hpp，增加了遥控器的部分。
    - 结构体`PacketRC`
    - PacketRC的toVector, fromVector函数

## 5. （待办） launch, yaml
- ~~需要增加一个节点serial_driver_starter, 它完成以下功能：读取header并判断是上/下C板，从而启动相应的节点。写launch文件，launch serial_driver_starter, 而不是像以前一样分别launch上下C板的node~~
- 不需要。只要固定USB口就可以了：上C板一定接某个口，下C板另一个口。不用另写节点，而是用launch文件launch NUC分别和上下C板通信的两个node.
-
## 6. （待办）sendData, receiveData中，处理遥控器packet
- 原先：只接收一个包;现在：还需要接收遥控器传来的包。

## 7. 调整工作空间的结构；尝试编译
- 有时编译`rm_vision_ws`的时候会死机；但是`serial_driver_ws`是在它之前编译的，我只需要看`serial_driver_ws`的报错（从而修改代码），所以可以不用编译所有的东西，而是在看到我想要的报错之后就停止。

## 8. （进行中）根据`serial_driver_ws`报错，更改代码
- 基本上都是因为依赖关系而报错。更改了CMakeLists的ament_target_dependencies，在参数中加了一些包。还有一些更改过的路径，也更新了。
- 但是，有一个依赖关系没有解决：`serial_driver_base.hpp` 开头`#include <serial_driver/serial_driver.hpp>`报错，说找不到包。（另外这个include语句是原封不动地从之前的`test`和`txt_serial_driver.hpp`那里抄过来的）。由于这个括号是尖括号而不是双引号，我认为这个`serial_driver`应该是ros2的一个包，而不是自己写的包。然而，当我询问github copilot的时候，他说ros2没有一个叫做serial_driver的包。我现在不知道该怎么得到这个包。
- 另外，`rm_vision_ws`里有一个`rm_serial_driver`的包，但我认为和这个没关系，也没有重名。