

# 编译

## scons
scons是一个类似make的工具，可以使用`brew install scons`进行安装

## gsl库
编译freesteam必须要gsl库，ubuntu下可以用命令`sudo apt-get install libgsl0-dev`进行安装。

## python2
freestream的scons配置文件是python2的语法，因此需要在当前目录下将python环境切换为python2，可以使用命令`pyenv local anaconda2-5.0.1`进行切换，前提是你已经安装了pyenv并使用pyenv安装了anaconda2。可以使用`pyenv versions`查看有哪些python版本可以用，如果当前系统下没有python2，可以使用`pyenv install --list`查看有哪些可以安装，选中其一并使用`pyenv install anaconda2-xxxx`进行安装。

## 编译安装
上面两个准备就绪之后直接使用命令`scons INSTALL_PREFIX=/usr/local install`进行编译安装，编译非常快速。
然后在`/usr/local/lib`目录下可以发现`libfreesteam.*`，并且在`/usr/local/include/freesteam`可以发现freesteam的头文件。

# 使用
编译命令中指定freesteam库的目录和名称即可，比如，
`gcc -o ./freesteam_test ./example.c -I/usr/local/include  -L/usr/local/lib -lfreesteam`
这个例子的编译指令写在了`example/makefile`里面了，直接执行`make`就可以编译出[例子](http://freesteam.sourceforge.net/example.php)