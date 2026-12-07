#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct blade {
  double efficiency;
  double expansion;
  const char *name;
};

#define BLADE_COUNT 3
struct blade BLADES[] = {
  {1.0, 1.4, "steel"}, 
   {1.1, 1.6, "extreme"}, 
   //{1.25, 1.8, "SiC-SiC"}, 
   {0.0, .75, "stator"}
};

double getExpansionIdealityMultiplier(double ideal, double actual) {
  if (ideal <= 0 || actual <= 0) {
    return 0;
  }
  return ideal < actual ? ideal / actual : actual / ideal;
}

double getIdealExpansionLevel(int depth, int flow_length, double ideal) {
  return pow(ideal, (depth + 0.5) / flow_length);
}

int expansion(int fluid_ideal, int flow_length) {
  double total_expansion = 1.0;
  double total_efficency = 0;
  int blades = 0;
  for (int i = 0; i < flow_length - 1; i++) {
    double ideal = getIdealExpansionLevel(i, flow_length, fluid_ideal);
    struct blade best_blade;
    double best_multiplier = -1;
    for (int j = 0; j < BLADE_COUNT; j++) {
      struct blade blade = BLADES[j];
      double potential_expansion = (total_expansion + total_expansion * blade.expansion) / 2;
      double potential_multiplier = getExpansionIdealityMultiplier(ideal, potential_expansion);
      if (potential_multiplier > best_multiplier) {
        best_blade = blade;
        best_multiplier = potential_multiplier;
      }
    }
    total_expansion *= best_blade.expansion;
    printf("%d: %s, %0.2lf%% / %0.2lf%%\n", i, best_blade.name, total_expansion * 100, ideal * 100);
    if (best_blade.efficiency > 0)
      blades++;
    total_efficency += best_blade.efficiency * best_multiplier;
  }
  
  struct blade best_blade;
  double best_multiplier = -1;
  for (int j = 0; j < 3; j++) {
    struct blade blade = BLADES[j];
    double potential_expansion = total_expansion * blade.expansion;
    double potential_multiplier = getExpansionIdealityMultiplier(fluid_ideal, potential_expansion);
    if (potential_multiplier > best_multiplier) {
      best_blade = blade;
      best_multiplier = potential_multiplier;
    }
  }
  double ideal = getIdealExpansionLevel(flow_length - 1, flow_length, fluid_ideal);
  double final_expansion = total_expansion * sqrt(best_blade.expansion);
  total_expansion *= best_blade.expansion;
  printf("%d: %s, %0.2lf%% / %0.2lf%%\n", flow_length - 1, best_blade.name, total_expansion * 100, ideal * 100);
  if (best_blade.efficiency > 0)
    blades++;
  total_efficency += best_blade.efficiency * getExpansionIdealityMultiplier(ideal, final_expansion);


  printf("Number of Blades: %d\n", blades);
  double rotor_efficiency = total_efficency / blades;
  printf("Rotor Efficiency: %0.2lf%%\n", rotor_efficiency * 100);
  printf("Total Expansion: %0.2lf%%\n", total_expansion * 100);
  double expansion_efficiency = getExpansionIdealityMultiplier(fluid_ideal, total_expansion);
  printf("Expansion Efficiency: %0.2lf%%\n", expansion_efficiency * 100);
  printf("Total Multipler: %0.2lf%%\n", rotor_efficiency * expansion_efficiency * 100);
  return 0;
}
int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Must include a program: `turbine <program>`\n");
    return 1;
  }
  char *program = argv[1];
  if (strcmp("expansion", program) == 0) {
    if (argc != 4) {
      printf("Improper number of arguments: `turbine expansion <ideal "
             "expansion> <flow length>`\n");
      return 2;
    }
    
    return expansion(atoi(argv[2]), atoi(argv[3]));
  }
}
