#ifndef NATION_H
#define NATION_H

#include <stdio.h>
#include <string.h>

int SNUM = 9;

extern const char *skill_names[10];
extern int skill_weights[10];

void setSN()
{
    // 直接为数组赋值
    skill_names[0] = "";
    skill_names[1] = "[ROAD TO BERLIN]Extra Health//2k";
    skill_names[2] = "[SIBERIAN TRANSFER]sort every line//2k";
    skill_names[3] = "[MONASTERY]uponline//1k";
    skill_names[4] = "[DEPTHS OF WINTER]extra kar//3k";
    skill_names[5] = "[STRATEGIC FOCUS]destroy enemy//1k";
    skill_names[6] = "[FRONT FORMATION]extra skill//2k";
    skill_names[7] = "--(WORKERS UNITE!)-- health to power//5k";

    skill_weights[0] = 0;
    skill_weights[1] = 30;
    skill_weights[2] = 30;
    skill_weights[3] = 30;
    skill_weights[4] = 25;
    skill_weights[5] = 15;
    skill_weights[6] = 30;
    skill_weights[7] = 15;
    //special skill:get 30 hp and 5 kar when start.
}

void SetUS(void){
    skill_names[0] = "";
    skill_names[1] = "[YANK]Extra Health//2k";
    skill_names[2] = "[A FEW GOOD MAN]sort every line//2k";
    skill_names[3] = "[ISLAND HOPPING]uponline//1k";
    skill_names[4] = "[SUPPLY LINE]extra kar//3k";
    skill_names[5] = "[HELL ON WHEELS]destroy enemy//1k";
    skill_names[6] = "[VICTORY GARDEN]extra skill//2k";
    skill_names[7] = "--(THE WAR MACHINE)-- whole power||20k";

    skill_weights[0] = 0;
    skill_weights[1] = 30;
    skill_weights[2] = 5;
    skill_weights[3] = 25;
    skill_weights[4] = 65;
    skill_weights[5] = 15;
    skill_weights[6] = 10;
    skill_weights[7] = 5;
    // special skill:when you add skills,get one kar.
}
void SetJN(void)
{
    skill_names[0] = "";
    skill_names[1] = "[LAST RITES]Extra Health//2k";
    skill_names[2] = "[FEIGNED RETREAT]sort every line//2k";
    skill_names[3] = "[FLIGHT TO OBLIVION]uponline//1k";
    skill_names[4] = "[CALM BEFORE THE STORM]extra kar//3k";
    skill_names[5] = "[EMPIRE OF THE SUN]destroy enemy//1k";
    skill_names[6] = "[THE TIDE TURNS]extra skill//2k";
    skill_names[7] = "--(TO THE LAST MAN)-- get kar||0k";

    skill_weights[0] = 0;
    skill_weights[1] = 30;
    skill_weights[2] = 20;
    skill_weights[3] = 20;
    skill_weights[4] = 25;
    skill_weights[5] = 105;
    skill_weights[6] = 40;
    skill_weights[7] = 55;
    // special skill:when you add skill,kill two enemys.
}

void SetGR(void) // 德国
{
    skill_names[1] = "[ALPENFESTUNG]Extra Health//2k";
    skill_names[2] = "[LUFTWAFFE]sort every line//2k";
    skill_names[3] = "[STUKA]uponline//1k";
    skill_names[4] = "[ME-163]extra kar//3k";
    skill_names[5] = "[BLITZKRIEG]destroy enemy//1k";
    skill_names[6] = "[ENIGMA]extra skill//2k";
    skill_names[7] = "--(KM-BISMARCK)-- attack rival||15(0)k";

    skill_weights[0] = 0;
    skill_weights[1] = 5; 
    skill_weights[2] = 35; 
    skill_weights[3] = 20; 
    skill_weights[4] = 30; 
    skill_weights[5] = 25; 
    skill_weights[6] = 60; 
    skill_weights[7] = 90;
}

void SetUK(void) 
{
    skill_names[1] = "[LEND-LEASE]Extra Health//2k";
    skill_names[2] = "[COMMANDOS]sort every line//2k";
    skill_names[3] = "[MARKET GARDEN]uponline//1k";
    skill_names[4] = "[ULTRA]extra kar//3k";
    skill_names[5] = "[DESERT RATS]destroy enemy//1k";
    skill_names[6] = "[BRITISH COMMONWEALTH]extra skill//2k";
    skill_names[7] = "--(RULE BRITANNIA!)-- good hp(>300)to power||8k";

    skill_weights[1] = 105;
    skill_weights[2] = 50;
    skill_weights[3] = 10; 
    skill_weights[4] = 25;
    skill_weights[5] = 15;
    skill_weights[6] = 40;
    skill_weights[7] = 55;
    //special skill:when you add skill,get 5 hp.
}
void choosenation(int cs)
{
    switch (cs)
    {
    case 1:
        setSN();
        break;
    case 2:
        SetUS();
        break;
    case 3:
        SetJN();
        break;
    case 4:
        SetGR();
        break;
    case 5:
        SetUK();
        break;
      default:
          // 默认设为苏联
          setSN();
          break;
      }
      
      skill_names[8] = "<THE BRIDGE TOO FAR> sub rival kar//2k";
      skill_weights[8] = 0;
      skill_names[9] = "<DEATH FROM THE AIR> sub rival time//3k";
      skill_weights[9] = 0;
}

#endif // NATION_H