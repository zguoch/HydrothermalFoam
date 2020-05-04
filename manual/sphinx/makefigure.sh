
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
    name=$1
    cd figures/python
    python $name.py
    mv $name.svg ../../$figpath
    mv $name.pdf ../../$figpath
    # mv out to the original path
    cd ../../
}
function makeDotfigures()
{
    name=$1
    cd figures/dot
    dot -Tsvg $name.dot -o $name.svg 
    dot -Tpdf $name.dot -o $name.pdf 
    mv $name.svg ../../$figpath
    mv $name.pdf ../../$figpath
    # mv out to the original path
    cd ../../
}

# latex figures
makelatexfigures

# python figures
makepythonfigures Gaussian_hf_2d
makepythonfigures Gaussian_T_2d
makepythonfigures model_helloworld
makepythonfigures model_nonUniformFixedValueBC
makepythonfigures model_timeDependentPerm
makepythonfigures model_gmsh

# graphviz figures
makeDotfigures map_cookbooks