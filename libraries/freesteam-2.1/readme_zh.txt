
# ChimneyFoam 利用OpenFOAM实现热液系统流体循环以及烟囱形成过程的数值模拟求解器

## OpenFOMA基本知识
 ### 量纲
 OpenFoam提供了对量纲的检查机制，如果方程两边的量纲不同，会出现运行时错误，并输出错误信息表示什么位置哪个方程的量纲不对。其实现方法是：提供七个基本单位（如下表），其他任何物理量都可以用这七个量纲导出（表示）。
| Property | Mass | Length | Time | Temperature | Quantity | Current | Luminuous Intensity |
|:--------:|:----:|:------:|:----:|:-----------:|:--------:|:-------:|:-------------------:|
|   名称   | 质量 |  长度  | 时间 |     温度    | 摩尔质量 |   电流  |         光强        |
|    SI    |  kg  |    m   |   s  |      K      |   kgmol  |    A    |          cd         |

例如热传导率的单位为\f$W/(m\cdot K)\f$，国际单位为\f$m\cdot kg\cdot s^{-3}\cdot K^{-1}\f$，在OpenFoam中的表示为:[1 1 -3 -1 0 0 0]；无量纲参数（如孔隙度）表示为[0 0 0 0 0 0 0]。各种物理量的国际单位转换见[WikiPedia](https://en.wikipedia.org/wiki/SI_derived_unit)。

## 测试模块
为了更好的实现热液系统数值模拟，有必要将每一个模块进行测试并与现有程序进行对比。

1. **标量传递模块(Advection-Diffusion)**

  在热液系统水质模拟中的能量方程其实就是一个瞬态的advection-diffusion方程。利用OpeenFOAM实现一个给定速度场和初始温度场的条件下，模拟温度传递过程。

2. **压力求解模块**

## 有用链接

* [各种物理量的国际单位](https://en.wikipedia.org/wiki/SI_derived_unit)


# OpenFoam中调用[freesteam](http://freesteam.sourceforge.net/example.php)

## 编译freesteam
首先对freesteam库进行编译，见(freesteam-2.1)[/MyData/Research/3-CodeProject/freesteam-2.1]

## 调用freesteam
虽然在一般的c++程序中（比如freesteam的example目录下的程序）可以直接调用freesteam库（只需在编译的时候加上-L库目录 和-lfreesteam即可）。
但是在openfoam中不可以直接这样操作，不然在运行的时候回出现类似下面这样的错误
```bash
openfoam dyld: lazy symbol binding failed: xxxxx
Symbol not found 
Expected in: flat namespace
```
正确的做法是定义两个头文件，一个是steam.H一个是IAPWS-IF97.H,就像[IAPWS-IF97-OF](https://github.com/romansCode/IAPWS-IF97-OF/tree/master/IAPWSThermo)那样（这个库已经fork到我自己的gihub里面了）。

* steam.H
```cpp

typedef struct SteamState_R1_struct{
	double p, T;
} SteamState_R1;

typedef struct SteamState_R2_struct{
	double p, T;
} SteamState_R2;

typedef struct SteamState_R3_struct{
	double rho, T;
} SteamState_R3;

typedef struct SteamState_R4_struct{
	double T, x;
} SteamState_R4;

typedef struct SteamState_struct{
	char region;
	union{
		SteamState_R1 R1;
		SteamState_R2 R2;
		SteamState_R3 R3;
		SteamState_R4 R4;
	};
} SteamState;
```
* IAPWS-IF97.H的部分代码
```cpp
#include "steam.H"

#ifdef __cplusplus
	#define EXTERN extern "C"
#else
	#define EXTERN extern
#endif 


//CL: 
EXTERN double freesteam_p(SteamState S);
```

然后在solver的主文件里面调用这个头文件
`#include"IAPWS-IF97.H"`
然后就可以使用了.

## 库的连接
链接库有两种方式，
### 第一种

是直接在`Make/options`文件中指定库的路径和名称然后wmake；

```bash
EXE_LIBS = \
    -lturbulenceModels \
    -lincompressibleTurbulenceModels \
    -lincompressibleTransportModels \
    -lfiniteVolume \
    -lfvOptions \
    -lsampling \
    -lmeshTools \
    -L/usr/local/lib \
    -lfreesteam
```

### 第二种

是在wmake的时候不管，但是在后期运行这个solver的时候再`system/controlDict`中指定lib的路径和名称

```bash
...
...

writeFormat ascii;

writePrecision 6;

writeCompression off;

timeFormat general;

timePrecision 6;

runTimeModifiable true;

libs 
( 
    "/usr/local/lib/libfreesteam.dylib.1.0" 
    "libdarcyFluxPressure.dylib" 
);
```

两种方法选其一即可。