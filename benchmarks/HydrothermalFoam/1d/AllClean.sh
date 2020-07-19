for i in {1,2,3}
do 
    cd h$i && ./clean.sh && cd ..
    cd v$i && ./clean.sh && cd ..
done