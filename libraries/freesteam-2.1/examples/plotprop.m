clc;clear;

load('TT.dat');
load('PP.dat');
load('RHO.dat');
load('CP.dat');
load('MU.dat');
load('ALPHA.dat');
load('BETA.dat');
load('REGION.dat');
load('H.dat');

% figure(1); pcolor(TT,PP,RHO); shading interp; title('RHO');colorbar;
% figure(2); pcolor(TT,PP,CP); shading interp; title('CP');colorbar;
figure(3); pcolor(TT,PP,MU); shading interp; title('MU');colorbar;
% % figure(6); pcolor(TT,PP,(REGION)); shading interp; title('region');colorbar;
% figure(7); pcolor(TT,PP,(H)); shading interp; title('enghalpy');colorbar;
% 
% figure(4); pcolor(TT,PP,log10(ALPHA)); shading interp; title('ALPHA');colorbar; 
% fprintf(1,'minALPHA: %f,  maxALPHA: %f\n',min(min(ALPHA)),max(max(ALPHA)));
% figure(5); pcolor(TT,PP,log10(BETA)); shading interp; title('BETA');colorbar;
% fprintf(1,'minBETA: %f,  maxBETA: %f\n',min(min(BETA)),max(max(BETA)));


data=load('/Users/zguo/MyData/Research/3-CodeProject/Chimney/INPUT/prost_tables_P2kbar_T1200.mat');
% figure(11); pcolor(data.TT,data.PP,data.RHO); shading interp; title('RHO');colorbar;
% figure(12); pcolor(data.TT,data.PP,data.CP); shading interp; title('CP');colorbar;
figure(13); pcolor(data.TT,data.PP,data.MU); shading interp; title('MU');colorbar;
% figure(14); pcolor(data.TT,data.PP,log10(data.ALPHA)); shading interp; title('ALPHA');colorbar;
% fprintf(1,'minALPHA: %f,  maxALPHA: %f\n',min(min(data.ALPHA)),max(max(data.ALPHA)));
% figure(15); pcolor(data.TT,data.PP,log10(data.BETA)); shading interp; title('BETA');colorbar;
% fprintf(1,'minBETA: %f,  maxBETA: %f\n',min(min(data.BETA)),max(max(data.BETA)));
% % figure(16); pcolor(data.TT,data.PP,(data.REGION)); shading interp; title('region');
% figure(17); pcolor(data.TT,data.PP,(data.H)); shading interp; title('enghalpy');colorbar;

% calculate difference between freesteam and lookuptable by PROST4.0
% plot_err(TT,PP,RHO,data,data.RHO,111,'RHO');
% plot_err(TT,PP,CP,data,data.CP,112,'CP');
plot_err(TT,PP,MU,data,data.MU,113,'MU');
% plot_err(TT,PP,ALPHA,data,data.ALPHA,114,'ALPHA');
% plot_err(TT,PP,BETA,data,data.BETA,115,'BETA');

function plot_err(TT,PP,prop1,data,prop2,figno,prop_name)
prop_new=interp2(data.TT,data.PP,prop2,TT,PP);
prop_err=abs(prop_new-prop1)./abs(prop1);
prop_err(prop_err<0.05)=0;
figure(figno); pcolor(TT,PP,(prop_err)); shading interp; title([prop_name ' error, PROST4.0-freesteam']);colorbar;
end