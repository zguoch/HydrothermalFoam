
figpath=source/_figures

function makelatexfigures()
{
    cd figures/latex
    # file tree of main program
    xelatex filetree_main.tex
    pdf2svg filetree_main.pdf filetree_main.svg
    mv filetree_main.svg ../../$figpath
    mv filetree_main.pdf ../../$figpath

    
    xelatex casetree_main.tex
    pdf2svg casetree_main.pdf casetree_main.svg
    mv casetree_main.svg ../../$figpath
    mv casetree_main.pdf ../../$figpath

    # mv out to the original path
    cd ../../
}
function makepythonfigures()
{
    cd figures/python
    python plot_gaussian_hf.py
    mv Gaussian_hf_2d.svg ../../$figpath
    mv Gaussian_hf_2d.pdf ../../$figpath

    python plot_gaussian_T.py
    mv Gaussian_T_2d.svg ../../$figpath
    mv Gaussian_T_2d.pdf ../../$figpath

    # mv out to the original path
    cd ../../
}
# latex figures
makelatexfigures

# python figures
makepythonfigures