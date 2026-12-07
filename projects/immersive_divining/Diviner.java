import stone.dataminecraft.shadow.com.fasterxml.jackson.databind.ObjectMapper;

import stone.dataminecraft.api.json.immersiveengineering.MineralVein;

public class Diviner {
  public static void main(String[] args) {
    ObjectMapper mapper = new ObjectMapper();
    mapper.readValue(new File("mineral_veins.json", MineralVein[].class));
  }
}
