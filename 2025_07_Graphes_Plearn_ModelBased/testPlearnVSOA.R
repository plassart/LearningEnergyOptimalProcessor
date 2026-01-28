library(ggplot2)
library(scales)

# Fonction pour charger une variable depuis un fichier .R dans un environnement temporaire
charger_overcostOAvsPl10000 <- function(path) {
  env <- new.env()
  source(path, local = env)     # charge dans l'env isolé
  return(env$overcostOAvsPl10000)               # retourne la variable 'bob'
}
charger_overcostPlvsOPT10000 <- function(path) {
  env <- new.env()
  source(path, local = env)     # charge dans l'env isolé
  return(env$overcostPlvsOPT10000)               # retourne la variable 'bob'
}
par(
  cex.main = 3,   # titre
  cex.lab  = 3, # axes
  cex.axis = 3  # tick labels
)

source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost2.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost123.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost123_p0_0.010000.txt")

# Impact du nombre de set de jobs analyse / test a priori pour 2 jobs max sauf si somme prona 0.7 pas atteint (ancienne fonction random )
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost123_p0_0.010000_nbSetJob_100.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost123_p0_0.010000_nbSetJob_200.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost123_p0_0.010000_nbSetJob_1000.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost123_p0_0.010000_nbSetJob_2000.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost123_p0_0.010000_nbSetJob_10000.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost123_p0_0.010000_nbSetJob_100000.txt")

source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_2_p0_0.010000_nbSetJob_200.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost2_p0_0.010000_nbSetJob_2000.txt")

source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_2_p0_0.010000_nbSetJob_200NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_2_p0_0.100000_nbSetJob_200NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_2_p0_0.001000_nbSetJob_200NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_2_p0_0.000100_nbSetJob_200NewRandomFunction.txt")

source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_2_p0_0.010000_nbSetJob_200NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_200NewRandomFunction.txt")

# Choisi pour les simulations
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")


## 2025/11/25 
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.200000_nbSetJob_100_NbJobMax_5_NewRandomFunction.txt")
##TODO tracer en fonction de MDPOPT, donc il faut remplacer les sorties R de OA vers OPT pour tracer les graphiques  
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5discount0.99_NewRandomFunction.txt")

# Convergence of P(a) towards P*(a)
pdf("ConvergencePL_boxplot.pdf", width = 12, height = 6);

par(mar = c(5, 5, 4, 2))  # marges : bas, gauche, haut, droite
nbrIter<-c(100,1000,10000,100000)
nbrIter<-log10(nbrIter)
plot(1,xlim=c(1.8,5.1),ylim=c(-0.01,0.20),type="n",xlab="Learning period",ylab=expression(paste("Learning error: ", bgroup("||",q[t]-q,"||")[1])),xaxt="n") 

boxplot(ecartPlearnPstar100,ecartPlearnPstar1000,ecartPlearnPstar10000,ecartPlearnPstar100000,at=nbrIter,add=T, yaxt="n",names=c("100","1000","10000","100000"),boxwex=0.2)
points(nbrIter[1],mean(ecartPlearnPstar100),lty=3,col="red",pch=19)
points(nbrIter[2],mean(ecartPlearnPstar1000),lty=3,col="red",pch=19)
points(nbrIter[3],mean(ecartPlearnPstar10000),lty=3,col="red",pch=19)
points(nbrIter[4],mean(ecartPlearnPstar100000),lty=3,col="red",pch=19)
lines(c(mean(ecartPlearnPstar100),mean(ecartPlearnPstar1000),mean(ecartPlearnPstar10000),mean(ecartPlearnPstar100000))~nbrIter,col="red")
# segments(0,mean(ecartPlearnPstar100),nbrIter[1],mean(ecartPlearnPstar100),col="red",lty=3)
# axis(2, at=mean(ecartPlearnPstar100),labels="7.5",col.axis="red", las=2, cex.axis=1.2, tck=-.01)
# segments(0,mean(ecartPlearnPstar10000),nbrIter[5],mean(ecartPlearnPstar10000),col="red",lty=3)
# axis(2, at=mean(ecartPlearnPstar10000),labels="1.1",col.axis="red", las=2, cex.axis=1.2, tck=-.01)
abline(h=0,lty=3)

dev.off()

############ CONVERGENCE PL avec violin graphe - test ggplot pour passer a la representation violin #### 
pdf("ConvergencePL_violin.pdf", width = 12, height = 6);

# ecart <- c(ecartPlearnPstar100, ecartPlearnPstar1000, ecartPlearnPstar10000, ecartPlearnPstar100000)
# iter <- c(rep(100, length(ecartPlearnPstar100)), rep(1000, length(ecartPlearnPstar1000)), rep(10000, length(ecartPlearnPstar10000)),rep(100000, length(ecartPlearnPstar100000)))
# df <- data.frame(iteration = factor(iter, levels = c(100, 1000, 10000, 100000)), log_iter = log10(iter), ecart = ecart)
ecart <- c(ecartPlearnPstar100, ecartPlearnPstar1000, ecartPlearnPstar10000, ecartPlearnPstar100000)
p0_vals <- c(1, 2, 5, 10)
iter <- factor(rep(p0_vals, times = c( length(ecartPlearnPstar100), length(ecartPlearnPstar1000), length(ecartPlearnPstar10000), length(ecartPlearnPstar100000))))
# Data frame final
df <- data.frame(ecart = ecart,iter = iter)

ymean = mean(ecartPlearnPstar100)
ymean2 = mean(ecartPlearnPstar100000)

ggplot(df, aes(x = iter, y = ecart)) +
  geom_violin(fill = "lightblue", color = "black", width = 1.5) +
  stat_summary(fun = mean, geom = "point", color = "red", size = 2) +
  stat_summary(fun = mean, geom = "line", aes(group = 1), color = "red") +
  geom_hline(yintercept = 0, linetype = "dashed") +
  # geom_vline(xintercept = log10(iter[1])-0.8, linetype = "dashed", color = "black") +  # ligne verticale
  scale_x_discrete(labels = c(expression(10^{2}), expression(10^{3}), expression(10^{4}), expression(10^{5}))) +
  scale_y_continuous(breaks = seq(0, 0.7, by = 0.1)) +
  labs(x = "Learning period", y = "Learning error") +
  #expression(paste("Learning error ", bgroup("||",q[t]-q,"||")[1]))) +
  annotate("segment", x = -Inf, xend = 1, y = ymean, yend = ymean, linetype = "dashed", color = "red") +
  annotate("text", x = -Inf, y = ymean, label = paste0(round(ymean, 3), "%"), vjust = -0.5, hjust=-0.1, size = 5, color = "red") +
  annotate("segment", x = 4, xend = Inf, y = ymean2, yend = ymean2, linetype = "dashed", color = "red") +
  annotate("text", x = Inf, y = ymean2, label = paste0(round(ymean2, 3), "%"), vjust = -0.5, hjust=1, size = 5, color = "red") +
  theme_bw() +
  theme(
    text = element_text(size = 20),
    axis.title = element_text(size = 20),
    axis.text  = element_text(size = 15),
    plot.title = element_text(size = 20)
  )
# theme_grey() pour avoir un fond gris
dev.off()

####### Overconsumption of OA vs Learning of Pmatrix  #### 
# # 100 iterations
# test1Gain<-c(1.24,0.00,20.98,2.71,3.48,7.92,14.65,3.03,8.33,8.72,2.73,0.70,3.14,2.67,15.30,35.70,34.22,22.06,1.49,18.70,0.00,0.00,28.23,4.28,3.39,6.39,0.00,0.00,1.15,27.60,11.24,7.09,4.11,0.00,3.81,25.63,0.00,3.59,0.00,0.00,0.00,17.80,0.00,12.70,1.18,0.00,11.66,21.09,6.26,20.30,2.34,12.42,21.83,0.00,4.08,3.45,0.00,3.45,0.00,21.13,2.12,3.78,0.00,20.66,4.23,26.46)
# # pct moyen pour 66 itérations : 8.35 % 
# # 1000 iterations
# test2Gain<-c(0.00,0.00,20.98,0.00,3.48,7.92,14.65,2.36,8.33,8.72,1.34,0.70,3.14,2.67,15.30,35.70,34.22,22.06,1.49,19.52,0.00,0.00,20.85,4.28,3.39,6.39,0.00,0.00,1.15,27.60,11.24,7.09,3.43,0.00,3.81,25.63,0.00,3.59,0.00,0.00,0.00,2.60,0.00,12.70,0.00,0.00,11.66,21.09,6.26,20.30,1.18,11.18,20.61,0.00,4.08,3.45,0.00,3.45,0.00,21.13,2.12,3.78,0.00,20.66,3.02,26.46)
# # pct moyen pour 66 itérations : 7.83 %  
# test3Gain<-c(0.00,0.00,22.13,0.00,3.48,7.92,14.65,2.36,8.33,8.72,2.73,0.70,3.14,2.67,15.30,35.70,34.22,22.06,1.49,19.52,0.00,0.00,28.23,4.28,3.39,6.39,0.00,0.00,1.15,27.60,11.24,7.09,2.76,0.00,3.81,25.63,0.00,3.59,0.00,0.00,0.00,2.60,0.00,12.70,1.18,0.00,11.66,21.09,0.00,20.30,2.34,11.18,20.61,0.00,4.08,3.45,0.00,3.45,0.00,21.13,2.12,3.78,0.00,20.66,4.23,26.46)
# #pct moyen pour 66 itérations : 7.93 % 
# # 100000 iterations
# test4Gain<-c(0.00,0.00,25.58,0.00,3.48,7.92,14.65,2.36,8.33,8.72,1.34,0.70,3.14,2.67,15.30,35.70,34.22,22.06,1.49,19.52,0.00,0.00,28.23,4.28,3.39,6.39,0.00,0.00,1.15,27.60,11.24,7.09,2.76,0.00,3.81,25.63,0.00,3.59,0.00,0.00,0.00,14.69,0.00,12.70,0.00,0.00,11.66,21.09,6.26,20.30,2.34,13.40,20.61,0.00,4.08,3.45,0.00,3.45,0.00,21.13,2.12,3.78,0.00,20.66,4.23,26.46);
# # pct moyen pour 66 itérations : 8.25 %
pdf("OverconsumptionOAvsPL_boxplot.pdf", width = 12, height = 6);
test1Gain<-overcostOAvsPl100
test2Gain<-overcostOAvsPl1000
test3Gain<-overcostOAvsPl10000
test4Gain<-overcostOAvsPl100000
m1<-signif(mean(test1Gain),2)
m4<-signif(mean(test4Gain),2)

nbrIter<-c(100,1000,10000,100000)
nbrIter<-log10(nbrIter)
par(mar = c(5, 4, 4, 4))  # marges : bas, gauche, haut, droite
# comparaison convergence
plot(1,xlim=c(nbrIter[1]-0.3,nbrIter[4]+0.2),ylim=c(0,40),type="n",xaxt="n",ylab="Over-consumption (%) of (OA) vs (L)",xlab="Learning period") 
boxplot(test1Gain,test2Gain,test3Gain,test4Gain,at=nbrIter,add=T, yaxt="n",names=c("100","1000","10000","100000"),boxwex=0.2)
points(nbrIter[1],mean(test1Gain),lty=3,col="red",pch=19)
points(nbrIter[2],mean(test2Gain),lty=3,col="red",pch=19)
points(nbrIter[3],mean(test3Gain),lty=3,col="red",pch=19)
points(nbrIter[4],mean(test4Gain),lty=3,col="red",pch=19)
lines(c(mean(test1Gain),mean(test2Gain),mean(test3Gain),mean(test4Gain))~nbrIter,col="red")

# Ligne pointillée partant de la gauche jusqu'à nbrIter[1] à hauteur mean(test1Gain)
segments(x0 = par("usr")[1], y0 = mean(test1Gain), x1 = nbrIter[1], y1 = mean(test1Gain), col = "red", lty = 3)
axis(2, at=mean(test1Gain),labels=m1,col.axis="red", las=2, cex.axis=1.2, tck=-.01)
# Ligne pointillée partant de nbrIter[4] jusqu'à la droite du graphique
segments(x0 = nbrIter[4], y0 = mean(test4Gain), x1 = par("usr")[2], y1 = mean(test4Gain), col = "red", lty = 3)
axis(4, at=mean(test4Gain),labels=m4,col.axis="red", las=2, cex.axis=1.2, tck=-.01)
abline(h=0,lty=3)
dev.off()

####### Overconsumption of MDPLearning vs MDPOptimal  #### 
pdf("OverconsumptionMDPLearnvsOPT_boxplot.pdf", width = 12, height = 6);
test1Gain<-overcostPlvsOPT100
test2Gain<-overcostPlvsOPT1000
test3Gain<-overcostPlvsOPT10000
test4Gain<-overcostPlvsOPT100000
m1<-signif(mean(test1Gain),2)
m4<-signif(mean(test4Gain),2)

nbrIter<-c(100,1000,10000,100000)
nbrIter<-log10(nbrIter)
par(mar = c(5, 4, 4, 4))  # marges : bas, gauche, haut, droite
# comparaison convergence
plot(1,xlim=c(nbrIter[1]-0.3,nbrIter[4]+0.2),ylim=c(0,40),type="n",xaxt="n",ylab="Over-consumption (%) of (L) vs (OPT)",xlab="Learning period") 
boxplot(test1Gain,test2Gain,test3Gain,test4Gain,at=nbrIter,add=T, yaxt="n",names=c("100","1000","10000","100000"),boxwex=0.2)
points(nbrIter[1],mean(test1Gain),lty=3,col="red",pch=19)
points(nbrIter[2],mean(test2Gain),lty=3,col="red",pch=19)
points(nbrIter[3],mean(test3Gain),lty=3,col="red",pch=19)
points(nbrIter[4],mean(test4Gain),lty=3,col="red",pch=19)
lines(c(mean(test1Gain),mean(test2Gain),mean(test3Gain),mean(test4Gain))~nbrIter,col="red")

# Ligne pointillée partant de la gauche jusqu'à nbrIter[1] à hauteur mean(test1Gain)
segments(x0 = par("usr")[1], y0 = mean(test1Gain), x1 = nbrIter[1], y1 = mean(test1Gain), col = "red", lty = 3)
axis(2, at=mean(test1Gain),labels=m1,col.axis="red", las=2, cex.axis=1.2, tck=-.01)
# Ligne pointillée partant de nbrIter[4] jusqu'à la droite du graphique
segments(x0 = nbrIter[4], y0 = mean(test4Gain), x1 = par("usr")[2], y1 = mean(test4Gain), col = "red", lty = 3)
axis(4, at=mean(test4Gain),labels=m4,col.axis="red", las=2, cex.axis=1.2, tck=-.01)
abline(h=0,lty=3)
dev.off()


####### Overconsumption of OA vs Learning of Pmatrix ####  

pdf("OverconsumptionOAvsPL.pdf", width = 12, height = 6);
#test1Gain<-c(0.00,0.00,22.13,0.00,3.48,7.92,14.65,2.36,8.33,8.72,2.73,0.70,3.14,2.67,15.30,35.70,34.22,22.06,1.49,19.52,0.00,0.00,28.23,4.28,3.39,6.39,0.00,0.00,1.15,27.60,11.24,7.09,2.76,0.00,3.81,25.63,0.00,3.59,0.00,0.00,0.00,2.60,0.00,12.70,1.18,0.00,11.66,21.09,0.00,20.30,2.34,11.18,20.61,0.00,4.08,3.45,0.00,3.45,0.00,21.13,2.12,3.78,0.00,20.66,4.23,26.46)
max(test1Gain)
# par(mfrow=c(1,2)) # separation en deux grqphe sur une figure

barplot(sort(test1Gain), ylim=c(min(test1Gain)-15,max(test1Gain)+2), col="blue", main="Over-consumption of OA vs (PL)", xlab="Simulation Number", ylab="Over-consumption (%)")
#for 70 different task sets with 1000 learning steps

test<-seq(1:length(test1Gain));
test<-test*1.2
abline(h=mean(test1Gain),col="red",lwd=2, cex =1.2)
cols<-c("red");#,NA,"blue",NA,"Darkgreen"
legend("topleft",c("Mean"),col=cols[1:7],bty="n", cex =1, lwd = 2);#,NA,"median",NA,"95% Confident Interval"pch=rep(19,2)
axis(2, at=mean(test1Gain),labels="6.40",col.axis="red", las=2, cex.axis=1.2, tck=-.01)

abs<-0;
for (i in 0:70) {
  if (i%%5==0) {
    abs<-c(abs,abs[length(abs)]+6);
  }
}
label<-0;
for (i in 2:length(abs)) {
  label<-c(label,abs[i]-i+1);
}
axis(1, at=abs,labels=label, las=2, cex.axis=1, tck=-.01)

# nbbar <-c(length(test1Gain[which(test1Gain< -0.1)])/length(test1Gain),length(test1Gain[which(test1Gain<=0)])/length(test1Gain), length(test1Gain[which(test1Gain<=5)])/length(test1Gain), length(test1Gain[which(test1Gain<=10)])/length(test1Gain),length(test1Gain[which(test1Gain<=15)])/length(test1Gain),length(test1Gain[which(test1Gain<=20)])/length(test1Gain),length(test1Gain)/length(test1Gain))
# nbbar<-nbbar*100;
# meanvalue<-c(mean(test1Gain[which(test1Gain< -0.01)]),mean(test1Gain[which(test1Gain<=0)]), mean(test1Gain[which(test1Gain<=5)]), mean(test1Gain[which(test1Gain<=10)]),mean(test1Gain[which(test1Gain<=15)]),mean(test1Gain[which(test1Gain<=20)]),mean(test1Gain))
# type=c("x < 0","x <= 0","x < 5","x < 10","x < 15","x < 20","x < 50");
# #colnames(nbbar) = type;
# barplot(nbbar, ylim=c(0,100),names=type, col="blue", main="Over-consumption OA versus (PL) gathering by Over-cost", xlab="Range of Over-consumption with x the Over-consumption", ylab="Number of simulations (%)")
# #with 1000 learning steps
# # box()
dev.off()

############# Overconsumption of OA vs Pl detaille par set de jobs simule 

pdf("OverconsumptionOAvsPLdetailed_barplot_0.90.pdf", width = 12, height = 6);
# Tri pour barplot
testGain<-overcostOAvsPl10000
# last_number <- as.numeric(sub(".*?(\\d+)$", "\\1", x))
df_sorted <- data.frame(Index = seq_along(testGain),
                        Value = sort(testGain))

# Graphique
ggplot(df_sorted, aes(x = factor(Index), y = Value)) +
  geom_bar(stat = "identity", fill = "blue") +
  geom_hline(yintercept = mean(testGain), color = "red", linetype = "dashed", size = 1) +
  annotate("text", x = 50, y = mean(testGain) + 2, label = paste("Mean =", round(mean(testGain), 2)), color = "red", size=5) +
  labs(x = paste("Simulation Number for the",length(overcostOAvsPl10000),"set of jobs"),
       y = "Over-consumption (%) of (OA) vs (L)") +
  scale_x_discrete(breaks = df_sorted$Index[seq(1, length(df_sorted$Index), by = 50)]) +
  # title = paste("Over-consumption of OA vs (L) after",last_number,"learning iterations for", length(overcostOAvsPl10000),"sets of jobs"),
  theme_bw() +
  # theme(axis.text.x = element_text(angle = 0, size = 6))  # Lisibilité des numéros
theme(
  text = element_text(size = 15),
  axis.title = element_text(size = 15),
  axis.text  = element_text(size = 15),
  plot.title = element_text(size = 15)
)
dev.off()


############# Overconsumption of MDPLearn vs MDPOPT par set de jobs simule 

pdf("OverconsumptionMDPLearnvsMDPOPT_barplot_100_0.90.pdf", width = 12, height = 6);
# Tri pour barplot
maxPlvsOPT<-max(overcostPlvsOPT100,overcostPlvsOPT100000)
minPlvsOPT<-min(overcostPlvsOPT100,overcostPlvsOPT100000)

testGain<-overcostPlvsOPT100
# last_number <- as.numeric(sub(".*?(\\d+)$", "\\1", x))
df_sorted <- data.frame(Index = seq_along(testGain),
                        Value = sort(testGain))

# Graphique
ggplot(df_sorted, aes(x = factor(Index), y = Value)) +
  geom_bar(stat = "identity", fill = "blue") +
  geom_hline(yintercept = mean(testGain), color = "red", linetype = "dashed", size = 1) +
  annotate("text", x = 50, y = mean(testGain) + 2, label = paste("Mean =", round(mean(testGain), 2)), color = "red",size=5) +
  labs(x = paste("Simulation Number for the",length(testGain),"set of jobs"),
       y = "Over-consumption (%) of (L) vs OPT") +
  scale_x_discrete(breaks = df_sorted$Index[seq(1, length(df_sorted$Index), by = 50)]) +
  # title = paste("Over-consumption of (L) vs OPT after",last_number,"learning iterations for", length(overcostOAvsPl10000),"sets of jobs"),
  theme_bw() +
  coord_cartesian(ylim = c(minPlvsOPT, maxPlvsOPT)) +  # <-- ici, échelle fixe
  theme(
    text = element_text(size = 15),
    axis.title = element_text(size = 15),
    axis.text  = element_text(size = 15),
    plot.title = element_text(size = 15)
  )
# theme(axis.text.x = element_text(angle = 0, size = 6))  # Lisibilité des numéros

dev.off()

############# Impact de la periode dapprentissage 

pdf("ImpactLearningperiod_OverconsumptionOAvsPL_violinGraph_0.90.pdf", width = 12, height = 6);

ecart <- c(overcostOAvsPl100, overcostOAvsPl1000, overcostOAvsPl1000, overcostOAvsPl10000)
iter <- c(rep(100, length(overcostOAvsPl100)), rep(1000, length(overcostOAvsPl1000)), rep(10000, length(overcostOAvsPl1000)),rep(100000, length(overcostOAvsPl10000)))
df <- data.frame(iteration = factor(iter, levels = c(100, 1000, 10000, 100000)), log_iter = log10(iter)*1.2, ecart = ecart)

ggplot(df, aes(x = log_iter, y = ecart, group = iteration)) +
  geom_violin(fill = "lightblue", color = "black", width = 1) +
  stat_summary(fun = mean, geom = "point", color = "red", size = 2) +
  stat_summary(fun = mean, geom = "line", aes(group = 1), color = "red") +
  geom_hline(yintercept = 0, linetype = "dashed") +
  # geom_vline(xintercept = log10(iter[1])-0.8, linetype = "dashed", color = "black") +  # ligne verticale
  scale_x_continuous(breaks = log10(c(100, 1000, 10000, 100000))*1.2,
                     labels = c(expression(10^2), expression(10^3),expression(10^4),expression(10^5))) +
  # scale_y_continuous(breaks = seq(0, 0.35, by = 0.05)) +
  geom_segment(aes(x = -Inf, xend = log10(100) * 1.2, y = mean(overcostOAvsPl100), yend = mean(overcostOAvsPl100)),color = "red", linetype = "dashed") +
  geom_segment(aes(x = log10(100000) * 1.2, xend = +Inf, y = mean(overcostOAvsPl10000), yend = mean(overcostOAvsPl10000)),color = "red", linetype = "dashed") +
  #annotate("text", x = -Inf, y = mean(overcostOAvsPl100)+2,label = paste(round(mean(overcostOAvsPl100),2),"%"),color = "red", hjust = -0.1, size = 5) +
  #annotate("text", x = log10(100000) * 1.18 + 0.15, y = mean(overcostOAvsPl100000)+2,label = paste(round(mean(overcostOAvsPl100000), 2),"%"),color = "red", hjust = -0.1, size = 5) +
  annotate("text", x = -Inf, y = mean(overcostOAvsPl100)+2,label = paste(round(mean(overcostOAvsPl100),2)),color = "red", hjust = -0.1, size = 5) +
  annotate("text", x = log10(100000) * 1.2 + 0.15, y = mean(overcostOAvsPl100000)+2,label = paste(round(mean(overcostOAvsPl100000), 2)),color = "red", hjust = -0.1, size = 5) +
  labs(x = "Learning period", y = expression("Over-consumption of (OA) vs (L) (%)")) +
  theme_bw() +
  theme(
    text = element_text(size = 15),
    axis.title = element_text(size = 15),
    axis.text  = element_text(size = 15),
    plot.title = element_text(size = 15)
  )

dev.off()


############# Impact de la periode dapprentissage overcostPlvsOPT

pdf("ImpactLearningperiod_OverconsumptionMDPlearnvsMDPOPT_violinGraph_0.90.pdf", width = 12, height = 6);

ecart <- c(overcostPlvsOPT100, overcostPlvsOPT1000, overcostPlvsOPT10000, overcostPlvsOPT100000)
iter <- c(rep(100, length(overcostPlvsOPT100)), rep(1000, length(overcostPlvsOPT1000)), rep(10000, length(overcostPlvsOPT10000)),rep(100000, length(overcostPlvsOPT100000)))
df <- data.frame(iteration = factor(iter, levels = c(100, 1000, 10000, 100000)), log_iter = log10(iter)*1.2, ecart = ecart)

ggplot(df, aes(x = log_iter, y = ecart, group = iteration)) +
  geom_violin(fill = "lightblue", color = "black", width = 1) +
  stat_summary(fun = mean, geom = "point", color = "red", size = 2) +
  stat_summary(fun = mean, geom = "line", aes(group = 1), color = "red") +
  geom_hline(yintercept = 0, linetype = "dashed") +
  # geom_vline(xintercept = log10(iter[1])-0.8, linetype = "dashed", color = "black") +  # ligne verticale
  scale_x_continuous(breaks = log10(c(100, 1000, 10000, 100000))*1.2,
                     labels = c(expression(10^2), expression(10^3),expression(10^4),expression(10^5))) +
  # scale_y_continuous(breaks = seq(0, 0.35, by = 0.05)) +
  geom_segment(aes(x = -Inf, xend = log10(100) * 1.2, y = mean(overcostPlvsOPT100), yend = mean(overcostPlvsOPT100)),color = "red", linetype = "dashed") +
  geom_segment(aes(x = log10(100000) * 1.2, xend = +Inf, y = mean(overcostPlvsOPT10000), yend = mean(overcostPlvsOPT10000)),color = "red", linetype = "dashed") +
  annotate("text", x = -Inf, y = mean(overcostPlvsOPT100)+1.3,label = paste(round(mean(overcostPlvsOPT100),2),"%"),color = "red", hjust = -0.1, size = 3.5) +
  annotate("text", x = log10(100000) * 1.2 + 0.15, y = mean(overcostPlvsOPT100000)+1.3,label = paste(round(mean(overcostPlvsOPT100000), 2),"%"),color = "red", hjust = -0.1, size = 3.5) +
  labs(x = "Learning period", y = expression("Over-consumption of (L) vs OPT (%)")) +
  theme_bw()

dev.off()

############# Impact de p0 sous graine 123, avec 5 jobs dont la somme des proba vaut 1-p0

# Comparaison avec Optimal 4/12/2025

source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.000100_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
overcostPlvsOPT10000_p0_0.000100 <- charger_overcostPlvsOPT10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.000100_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.001000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
overcostPlvsOPT10000_p0_0.001000 <- charger_overcostPlvsOPT10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.001000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
overcostPlvsOPT10000_p0_0.010000 <- charger_overcostPlvsOPT10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.100000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
overcostPlvsOPT10000_p0_0.100000 <- charger_overcostPlvsOPT10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.100000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.200000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
overcostPlvsOPT10000_p0_0.200000 <- charger_overcostPlvsOPT10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.200000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.300000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")
overcostPlvsOPT10000_p0_0.300000 <- charger_overcostPlvsOPT10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.300000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction.txt")

ecartp0 <- c(overcostPlvsOPT10000_p0_0.300000,overcostPlvsOPT10000_p0_0.200000,overcostPlvsOPT10000_p0_0.100000, overcostPlvsOPT10000_p0_0.010000, overcostPlvsOPT10000_p0_0.001000,overcostPlvsOPT10000_p0_0.001000)

TODO

source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
overcostPlvsOPT10000_p0_0.010000 <- charger_overcostPlvsOPT10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")

source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.100000_nbSetJob_2000_NbJobMax_5discount0.99_NewRandomFunction.txt")
overcostPlvsOPT10000_p0_0.100000<-charger_overcostPlvsOPT10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.100000_nbSetJob_2000_NbJobMax_5discount0.99_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
overcostPlvsOPT10000_p0_0.200000 <- charger_overcostPlvsOPT10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.200000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.300000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction")
overcostPlvsOPT10000_p0_0.300000 <- charger_overcostPlvsOPT10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.300000_nbSetJob_2000_NbJobMax_5discount0.90_NewRandomFunction")


# TODO a tester
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.300000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
overcostOAvsPl10000_p0_0.300000 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.300000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.200000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
overcostOAvsPl10000_p0_0.200000 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.200000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.100000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
overcostOAvsPl10000_p0_0.100000 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.100000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
overcostOAvsPl10000_p0_0.010000 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.001000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
overcostOAvsPl10000_p0_0.001000 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.001000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.000100_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
overcostOAvsPl10000_p0_0.000100 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.000100_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
ecartp0 <- c(overcostOAvsPl10000_p0_0.100000, overcostOAvsPl10000_p0_0.010000, overcostOAvsPl10000_p0_0.001000, overcostOAvsPl10000_p0_0.000100)

pdf("Impactp0_OverconsumptionOAvsPL_violinGraph.pdf", width = 12, height = 6);

ecartp0 <- c(overcostOAvsPl10000_p0_0.300000,overcostOAvsPl10000_p0_0.200000,overcostOAvsPl10000_p0_0.100000, overcostOAvsPl10000_p0_0.010000, overcostOAvsPl10000_p0_0.001000, overcostOAvsPl10000_p0_0.000100)
p0_vals <- c(1,2,3,4,5,6)
# Créer un vecteur d’étiquettes répétées pour chaque valeur de p0
p0_factor <- factor(rep(p0_vals, times = c( length(overcostOAvsPl10000_p0_0.300000),length(overcostOAvsPl10000_p0_0.200000),length(overcostOAvsPl10000_p0_0.100000), length(overcostOAvsPl10000_p0_0.010000), length(overcostOAvsPl10000_p0_0.001000), length(overcostOAvsPl10000_p0_0.000100))))
# Data frame final
df <- data.frame(ecartp0 = ecartp0,p0 = p0_factor)

ymean = mean(overcostOAvsPl10000_p0_0.300000)
ymean2 = mean(overcostOAvsPl10000_p0_0.000100)
# Violin plot avec échelle log en abscisse
ggplot(df, aes(x = p0, y = ecartp0)) +
  geom_violin(fill = "lightblue", color="black", width = 0.5) +
  stat_summary(fun = mean, geom = "point", color = "red", size = 2) +
  stat_summary(fun = mean, geom = "line", aes(group = 1), color = "red") +
  scale_y_continuous(name = "Over-consumption of (OA) vs (L) (%)") +
  scale_x_discrete(name = paste0("Probability of no jobs arrival ",expression(p[0])),
                   labels = c("0.3", "0.2", "0.1", expression(10^{-2}), expression(10^{-3}), expression(10^{-4}))) +
  geom_hline(yintercept = 0, linetype = "dashed") +
  theme_minimal() +
  annotate("segment", x = -Inf, xend = 1, y = ymean, yend = ymean, linetype = "dashed", color = "red") +
  annotate("text", x = -Inf, y = ymean, label = paste0(round(ymean, 1), "%"), vjust = -0.5, hjust=0.02, size = 3.5, color = "red") +
  annotate("segment", x = 4, xend = Inf, y = ymean2, yend = ymean2, linetype = "dashed", color = "red") +
  annotate("text", x = Inf, y = ymean2, label = paste0(round(ymean2, 1), "%"), vjust = -0.5, hjust=1, size = 3.5, color = "red") +
  theme_bw()
  # ggtitle("Over-consumption of OA vs (PL) (%)") +
  # theme(plot.title = element_text(hjust = 0.5))

dev.off()

############# IMPACT du nombre de jobs present

# test nbre de jobs 200
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_200NewRandomFunction_nbJobMax_2.txt")
overcostOAvsPl10000_p0_nbJobMax2 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_200NewRandomFunction_nbJobMax_2.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_200NewRandomFunction_nbJobMax_3.txt")
overcostOAvsPl10000_p0_nbJobMax3 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_200NewRandomFunction_nbJobMax_3.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_200NewRandomFunction_nbJobMax_4.txt")
overcostOAvsPl10000_p0_nbJobMax4 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_200NewRandomFunction_nbJobMax_4.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_200NewRandomFunction_nbJobMax_5.txt")
overcostOAvsPl10000_p0_nbJobMax5 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_200NewRandomFunction_nbJobMax_5.txt")

# test nbre jobs 2000
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_6_NewRandomFunction.txt")
overcostOAvsPl10000_p0_nbJobMax6 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_6_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
overcostOAvsPl10000_p0_nbJobMax5 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_5_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_4_NewRandomFunction.txt")
overcostOAvsPl10000_p0_nbJobMax4 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_4_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_3_NewRandomFunction.txt")
overcostOAvsPl10000_p0_nbJobMax3 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_3_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_2_NewRandomFunction.txt")
overcostOAvsPl10000_p0_nbJobMax2 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_2_NewRandomFunction.txt")
source("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_1_NewRandomFunction.txt")
overcostOAvsPl10000_p0_nbJobMax1 <- charger_overcostOAvsPl10000("/Users/plassars/Desktop/LearningP/finite_case/output_files/2025_donneesR_learningPAndOvercost_graine_123_p0_0.010000_nbSetJob_2000_NbJobMax_1_NewRandomFunction.txt")

pdf("ImpactNbreJobs_OverconsumptionOAvsPL_violinGraph.pdf", width = 12, height = 6);

ecartp0 <- c(overcostOAvsPl10000_p0_nbJobMax2, overcostOAvsPl10000_p0_nbJobMax3, overcostOAvsPl10000_p0_nbJobMax4, overcostOAvsPl10000_p0_nbJobMax5,overcostOAvsPl10000_p0_nbJobMax6)
p0_vals <- c(2, 3, 4, 5, 6)
# Créer un vecteur d’étiquettes répétées pour chaque valeur de p0
p0_factor <- factor(rep(p0_vals, times = c( length(overcostOAvsPl10000_p0_nbJobMax2), length(overcostOAvsPl10000_p0_nbJobMax3), length(overcostOAvsPl10000_p0_nbJobMax4), length(overcostOAvsPl10000_p0_nbJobMax5), length(overcostOAvsPl10000_p0_nbJobMax6))))
# Data frame final
df <- data.frame(ecartp0 = ecartp0,p0 = p0_factor)

ymean = mean(overcostOAvsPl10000_p0_nbJobMax2)
ymean2 = mean(overcostOAvsPl10000_p0_nbJobMax6)
# Violin plot avec échelle log en abscisse
ggplot(df, aes(x = p0, y = ecartp0)) +
  geom_violin(fill = "lightblue", color="black", width = 1.3) +
  stat_summary(fun = mean, geom = "point", color = "red", size = 2) +
  stat_summary(fun = mean, geom = "line", aes(group = 1), color = "red") +
  scale_y_continuous(name = "Over-consumption of (OA) vs (L) (%)") +
  scale_x_discrete(name = paste0("Maximal number of jobs"),
                   labels = c("2", "3", "4", "5", "6")) +
  geom_hline(yintercept = 0, linetype = "dashed") +
  theme_minimal() +
  annotate("segment", x = -Inf, xend = 1, y = ymean, yend = ymean, linetype = "dashed", color = "red") +
  annotate("text", x = -Inf, y = ymean, label = paste0(round(ymean, 1), "%"), vjust = -0.5, hjust=-0.2, size = 3.5, color = "red") +
  annotate("segment", x = 5, xend = Inf, y = ymean2, yend = ymean2, linetype = "dashed", color = "red") +
  annotate("text", x = Inf, y = ymean2, label = paste0(round(ymean2, 1), "%"), vjust = -0.5, hjust=1, size = 3.5, color = "red") +
  theme_bw()
  # theme(
  # panel.background = element_rect(fill = "transparent", color = NA),  # transparent plot bg
  # plot.background = element_rect(fill = "transparent", color = NA),   # transparent full bg
  # panel.grid.major = element_line(color = "grey"),  # major grid lines black
  # panel.grid.minor = element_line(color = "grey"),  # minor grid lines black
  # axis.line = element_line(color = "black"),         # axis lines black
  # axis.ticks = element_line(color = "black"),        # axis ticks black
  # text = element_text(color = "black")               # text color black
  # )

dev.off()





# # Calcul des pourcentages
# nbbar <- c(
#   mean(test1Gain < -0.1),
#   mean(test1Gain <= 0),
#   mean(test1Gain <= 5),
#   mean(test1Gain <= 10),
#   mean(test1Gain <= 15),
#   mean(test1Gain <= 20),
#   1.0  # 100% pour toutes les données
# ) * 100
# 
# type <- c("x < 0", "x <= 0", "x < 5", "x < 10", "x < 15", "x < 20", "x < 50")
# 
# df_range <- data.frame(Range = factor(type, levels = type), Percentage = nbbar)
# 
# # Graphique
# ggplot(df_range, aes(x = Range, y = Percentage)) +
#   geom_bar(stat = "identity", fill = "blue") +
#   ylim(0, 100) +
#   labs(title = "Over-consumption OA vs (PL) grouped by Over-cost range",
#        x = "Over-consumption Range (x in %)",
#        y = "Percentage of Simulations (%)") +
#   theme_minimal()

#### Sous format ggplot - violin #### 


# # Création d'un data.frame
# df <- data.frame(OverConsumption = test1Gain)
# mean_val <- mean(test1Gain)
# 
# # Violin plot
# ggplot(df, aes(x = "OA_vs_PL", y = OverConsumption)) +
#   geom_violin(fill = "skyblue", color = "darkblue", trim = FALSE) +
#   geom_boxplot(width = 0.1, fill = "white", outlier.color = "red", outlier.shape = 8) +
#   geom_hline(yintercept = mean(test1Gain), color = "red", linetype = "dashed", size = 1) +
#   annotate("text", x = 0.6, y = mean_val + 1.5, # Position un peu au-dessus de la moyenne
#            label = paste("Mean =", round(mean_val, 2)),
#            color = "red", size = 5, fontface = "bold", hjust=1) +
#   labs(title = "Violin Plot - Over-consumption of OA vs (PL)",
#        x = "Simulation Group",
#        y = "Over-consumption (%)") +
#   theme_minimal()

# testGain <- overcostOAvsPl100
# df_violin <- data.frame(Value = testGain)
# 
# # Graphique Violin Plot
# ggplot(df_violin, aes(x = "", y = Value)) +
#   geom_violin(fill = "lightblue", color = "blue") +
#   geom_boxplot(width = 0.1, fill = "white", outlier.color = "red") +
#   geom_hline(yintercept = mean(testGain), color = "red", linetype = "dashed", size = 1) +
#   annotate("text", x = 1.2, y = mean(testGain) + 1, 
#            label = paste("Mean =", round(mean(testGain), 2)), 
#            color = "red", hjust = 0) +
#   labs(title = "Over-consumption of OA vs (PL)",
#        x = "",
#        y = "Over-consumption (%)") +
#   theme_minimal()
