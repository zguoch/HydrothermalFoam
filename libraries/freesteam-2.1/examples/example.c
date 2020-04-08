/*
This is a simple example of a C program that calculates using steam properties
from freesteam.

It demonstrates use of a few of the basic capabilities of freesteam. It
calculates the rise in temperature seen in isentropic compression of a sample
of steam initially at 1 bar, 400 K, to a final pressure of 10 bar. It also
calculates the saturation temperature for steam at that final pressure.
*/

#include <stdio.h>
#include "IAPWS-97.H"
#define IAPWS97_TCRIT 647.096 /* K */
#define IAPWS97_PCRIT 22.064e6 /* Pa */
#define IAPWS97_RHOCRIT 322. /* kg/m³ */
void caltable();
void singletest();
void calculateProperties_h
(
    SteamState S, 
    double &h, 
    double &rho, 
    double &mu, 
    double &kappa, 
	double &beta,
	double &cp,
	int &region
);
int main(void)
{
	// caltable();
	singletest();
}
void singletest()
{
    double T0,p0;
    double h,rho,psi,drhodh,mu,alpha,beta,kappa,lambda,cp,x; 
    int region;
    T0=400+273.15;
    p0=400e5;
	SteamState S = freesteam_set_pT(p0,T0);
	rho=freesteam_rho(S);
	cp=freesteam_cp(S);
	mu=freesteam_mu(S);
	region= freesteam_region(S);
	printf("rho: %lf,  mu: %lf   cp: %lf   region: %d\n",rho,mu,cp,region);

    calculateProperties_h(S,h,rho,mu,beta,alpha,cp,region);
	printf("calculateProperties_h rho: %lf,  mu: %lf   cp: %lf   region: %d,  x: %lf\n",rho,mu,cp,region,x);

    // T0=673.15;
    // p0=4.61144e+07;
	// S = freesteam_set_pT(p0,T0);
	// rho=freesteam_rho(S);
	// cp=freesteam_cp(S);
	// mu=freesteam_mu(S);
	// region= freesteam_region(S);
    // printf("freesteam_* rho: %lf,  mu: %lf   cp: %lf   region: %d\n",rho,mu,cp,region);
    // calculateProperties_h(S,h,rho,mu,beta,alpha,cp,region);
	// printf("calculateProperties_h rho: %lf,  mu: %lf   cp: %lf   region: %d,  x: %lf, alpha: %lf, beta: %lf\n",
    //                                     rho,mu,cp,region,x,alpha,beta);
}
void caltable()
{
	FILE* fp_T=fopen("TT.dat","w");
	FILE* fp_P=fopen("PP.dat","w");
	FILE* fp_rho=fopen("RHO.dat","w");
	FILE* fp_cp=fopen("CP.dat","w");
	FILE* fp_mu=fopen("MU.dat","w");
	FILE* fp_alpha=fopen("ALPHA.dat","w");
	FILE* fp_beta=fopen("BETA.dat","w");
	FILE* fp_region=fopen("REGION.dat","w");
	FILE* fp_h=fopen("H.dat","w");
	// properties
	double h,rho,mu,alpha,beta,cp; 
	int region;
    for(double p=MINP_FREESTEAM;p<MAXP_FREESTEAM;p=p+4E5)
	{
        for(double T=MINT_FREESTEAM;T<MAXT_FREESTEAM;T=T+4)
		{
			SteamState S = freesteam_set_pT(p,T);
			calculateProperties_h(S,h,rho,mu,beta,alpha,cp,region);
			fprintf(fp_T,"%lf ",T-273.15);
			fprintf(fp_P,"%lf ",p);
			fprintf(fp_rho,"%lf ",rho);
			fprintf(fp_cp,"%lf ",cp);
			fprintf(fp_mu,"%lf ",mu);
			fprintf(fp_alpha,"%.6E ",alpha);
			fprintf(fp_beta,"%.6E ",beta);
			fprintf(fp_region,"%d ",region);
			fprintf(fp_h,"%lf ",h);
		}
		fprintf(fp_T,"\n");
		fprintf(fp_P,"\n");
		fprintf(fp_rho,"\n");
		fprintf(fp_cp,"\n");
		fprintf(fp_mu,"\n");
		fprintf(fp_alpha,"\n");
		fprintf(fp_beta,"\n");
		fprintf(fp_region,"\n");
		fprintf(fp_h,"\n");
	}
	fclose(fp_T);
	fclose(fp_P);
	fclose(fp_rho);
	fclose(fp_cp);
	fclose(fp_mu);
	fclose(fp_alpha);
	fclose(fp_beta);
	fclose(fp_region);
	fclose(fp_h);
}

void calculateProperties_h
(
    SteamState S, 
    double &h, 
    double &rho, 
    double &mu, 
    double &kappa, 
	double &beta,
	double &cp,
	int &region
)
{
    double p,T;
    region=freesteam_region(S);

    if (region==1)
    {
        p=S.R1.p;
        T=S.R1.T;
        rho=1/freesteam_region1_v_pT(S.R1.p,S.R1.T);
        h=freesteam_region1_h_pT(S.R1.p,S.R1.T);

        //Cl: note: in FreeStream, beta=1/V*(dV/dP)_P=const is called alphaV (in this region)
        //Cl: note: in FreeStream, kappa=1/V*(dV/dP)_T=const is called kappaT (in this region)
        kappa=freesteam_region1_kappaT_pT(S.R1.p,S.R1.T);
        beta=freesteam_region1_alphav_pT(S.R1.p,S.R1.T);
        cp=freesteam_region1_cp_pT(S.R1.p,S.R1.T);
 
        //CL: getting transport properties
        mu=freesteam_mu_rhoT(rho, T);
    }
    else if (region==2)
    {
        p=S.R2.p;
        T=S.R2.T;
        rho=1/freesteam_region2_v_pT(S.R2.p,S.R2.T);
        h=freesteam_region2_h_pT(S.R2.p,S.R2.T);
        // x=1;

        //Cl: note: in FreeStream, beta=1/V*(dV/dP)_P=const is called alphaV (in this region)
        //Cl: note: in FreeStream, kappa=1/V*(dV/dP)_T=const is called kappaT (in this region)
        kappa=freesteam_region2_kappaT_pT(S.R2.p,S.R2.T);
        beta=freesteam_region2_alphav_pT(S.R2.p,S.R2.T);
        cp=freesteam_region2_cp_pT(S.R2.p,S.R2.T);

        //CL: getting transport properties
        mu=freesteam_mu_rhoT(rho, T);
    }
    else if (region==3)
    {
        double gamma,cv;
 
        rho=S.R3.rho;
        T=S.R3.T;
        p=freesteam_region3_p_rhoT(S.R3.rho,S.R3.T);
        h=freesteam_region3_h_rhoT(S.R3.rho,S.R3.T);
        gamma=freesteam_region3_alphap_rhoT(S.R3.rho,S.R3.T);
        cp=freesteam_region3_cp_rhoT(S.R3.rho,S.R3.T);
        cv=freesteam_region3_cv_rhoT(S.R3.rho,S.R3.T);
        beta=(cp-cv)/(S.R3.T/S.R3.rho*p*gamma);
        kappa=(cp-cv)/(S.R3.T/S.R3.rho*p*p*gamma*gamma);

        //CL: getting transport properties
        mu=freesteam_mu_rhoT(rho, T);
    }
    else if (region==4)
    {
        double rhov,rhol,betav,betal,kappav,kappal,vv,vl,cpl,cpv,hl,hv,cp;
        double dvldp,dvvdp,dhldp,dhvdp;
        double dpdT,dvdh,dvdp,dxdp;

        SteamState Sl,Sv;
      
        // x=S.R4.x;
        T=S.R4.T;
        rho=1/freesteam_region4_v_Tx(S.R4.T,S.R4.x);
        h=freesteam_region4_h_Tx(S.R4.T,S.R4.x);
        p=freesteam_region4_psat_T(S.R4.T);
        cp=freesteam_region4_cp_Tx(S.R4.T,S.R4.x);
        //CL: Getting density on the vapour and liquid lines
        rhov=freesteam_region4_rhog_T(S.R4.T);
        rhol=freesteam_region4_rhof_T(S.R4.T);
        vv=1/rhov;
        vl=1/rhol;
        //CL: getting derivatives --> this is a bit tricky inside the vapor dome
        dpdT=freesteam_region4_dpsatdT_T(S.R4.T);
	    // getting the states outside the vapour dome 
        Sl=freesteam_set_pv(p,vl-0.0000001);  //inside region 1
        Sv=freesteam_set_pv(p,vv+0.0000001);  //inside region 2
  
        kappal=freesteam_region1_kappaT_pT(Sl.R1.p,Sl.R1.T);
        kappav=freesteam_region2_kappaT_pT(Sv.R2.p,Sv.R2.T);

        betal=freesteam_region1_alphav_pT(Sl.R1.p,Sl.R1.T);
        betav=freesteam_region2_alphav_pT(Sv.R2.p,Sv.R2.T);

        cpl=freesteam_region1_cp_pT(Sl.R1.p,Sl.R1.T);
        cpv=freesteam_region2_cp_pT(Sv.R2.p,Sv.R2.T);

        hl=freesteam_region1_h_pT(Sl.R1.p,Sl.R1.T);
        hv=freesteam_region2_h_pT(Sv.R2.p,Sv.R2.T);
        //calculation derviatives on liquid and vapour line
        dvldp=betal*vl/dpdT-kappal*vl;
        dvvdp=betav*vv/dpdT-kappav*vv;
        dhldp=vl*(1-betal*Sl.R1.T)+cpl/dpdT;
        dhvdp=vv*(1-betav*Sv.R2.T)+cpl/dpdT;
        dxdp=-dhldp/(hv-hl)
                 +(h-hl)/((hv-hl)*(hv-hl))
                     *(dhvdp-dhldp);
        //CL: getting transport properties
        mu=freesteam_mu_rhoT(rho, T);
    }
    else
    {
        printf("IAPWS-IF97 error, outside the regions 1-4\n");
    }
}