#include <iostream> 
#include <string>
#include <thread>
#include <chrono> 
using namespace std;

class GameObject
{
protected:
int x;
int y;
char symbol;
bool active;

public:
GameObject(int startX, int startY, char look)
{
  x = startX;
  y = startY;
  symbol = look;
  active = true;
}
//virtual ~GameObject()

int getX() const 
{
  return x;
}
int getY() const
{
  return y;
}
char getSymbol() const
{
  return symbol;
}
bool isActive() const
{
  return active;
}

void deactivate()
{
  active = false;
}

virtual void update() = 0;
virtual void handleCollision(GameObject& other) = 0;
};

class GameObjectCoordinates
{
public:
int x;
int y;
char symbol;

GameObjectCoordinates (int x, int y, char symbol)
{
  this->x = x;
  this->y = y;
  this->symbol = symbol;
}
};

class PlayerVehicle : public GameObject
{
private:
int score;

public:
PlayerVehicle(int startX, int startY)
    :GameObject (startX, startY, 'P')
{
  score = 0;
}

void update() override
{
  char userChoice;
  cout << "Enter ( w / a / s / d )";
  cin >> userChoice;

  if (userChoice == 'w')
  {
    y = y-1;
  }
  else if (userChoice == 'a')
    {
      x = x-1;
    }
  else if (userChoice == 's')
    {
      y = y+1;
    }
   else if (userChoice == 'd')
    {
      x = x+1;
    }
};

void handleCollision(GameObject& other) override
{
  if (other.getSymbol() == 'E') { active = false; }
  if (other.getSymbol() == 'B') { score += 10; } 
}

int getScore() const
{
  return score;
}
};

//___________________________

class EnemySprite: public GameObject
{
public:
EnemySprite(int startX, int startY, char look) //symbol = look
   : GameObject(startX, startY, look) {}

void handleCollision(GameObject& other) override
{
  if (other.getSymbol() == 'P')
  {
    other.deactivate();
  }
}
};

//--------------------------
class ScoutAlien : public EnemySprite
{
public:
ScoutAlien(int startX, int startY)
   :EnemySprite(startX, startY, 'S') {}

void update() override
{
  x += 1;
  if (x >= 20)
  {
    x = 0;
  }
}

void handleCollision(GameObject& other) override
{
  if (other.getSymbol() == 'P')
  {
    deactivate();
  }
}
};
//--------------------------

class BossMonster : public EnemySprite
{
private:
int health;
bool moveDown;

public:
BossMonster (int startX, int startY)
   :EnemySprite(startX, startY, 'B') 
{
  this->health = 3;
  moveDown = true;
}

void update() override
{
  if (moveDown)
  {
    y++;
  }
  else
  {
    y--;
  }
  moveDown = !moveDown;
}

void handleCollision(GameObject& other) override
{
   if (other.getSymbol() == 'P')
    {
       health -= 1;
    }
  
  if (health == 0)
  {
    deactivate();
  }
}
};

class GameManager
{
private:
GameObject *entities[100]; // арр оф поинтерс
int gridWidth;
int gridHeight;
int count;

public:
GameManager(int width, int height)
{
  gridWidth = width;
  gridHeight = height;
  count = 0;
}

void spawnObject(GameObject* obj)
{
  entities[count] = obj;// этот объект может быть кем-то из трех
  count++;
}

void updateAll()
{
  for (int i = 0; i < count; i++)
    {
      entities[i]->update();
    }
}

void processCollisions()
{
  for (size_t i = 0; i < count; ++i)
  {
    for (size_t j = i + 1; j < count; ++j)
    {
      if (entities[i]->isActive() && entities[j]->isActive()) 
      {
        if (entities[i]->getX() == entities[j]->getX() && 
          entities[i]->getY() == entities[j]->getY()) 
        {
          // Trigger bidirectional polymorphic responses!
          entities[i]->handleCollision(*entities[j]);
          entities[j]->handleCollision(*entities[i]);
        }
      }
    }
  }
}

void renderGrid() const //5.2
{
  for (int i = 0; i < gridHeight; i ++)
    {
      for(int j = 0; j < gridWidth; j ++ )
        {
           bool found = false;
           for (int z = 0; z < count; z++) 
             {
               if (j == entities[z]-> getX() && i == entities[z]-> getY() && entities[z]->isActive() == true)
               {
                  cout << entities[z]->getSymbol();
                  found = true;
                  break;
               }
             }
          if(found == false)
          {
            cout << "*";
          }
        }
      cout << endl;
    }
}
};


  int main() 
  {
  // Phase 1: Initialize the core engine manager (Width=20, Height=10)
    GameManager manager(21, 11);
  // Phase 2: Allocate entities dynamically and register them
    PlayerVehicle* player = new PlayerVehicle(13, 5);
    ScoutAlien* scout = new ScoutAlien(13, 5);
    BossMonster* boss = new BossMonster(15, 5);
 
    manager.spawnObject(player);
    manager.spawnObject(scout);
    manager.spawnObject(boss);
    std::cout << "--- Retro Arcade Engine Initialized ---" << std::endl;
  // Phase 3: Run execution ticks for 5 iteration cycles
    for (int frame = 1; frame <= 100; ++frame) 
    { 
      std::cout << "\nFrame Loop Tick: " << frame << std::endl;
      manager.renderGrid();
      manager.updateAll();
      manager.processCollisions();
      
      if (!player->isActive()) 
      {
        std::cout << "Game Over! Player vehicle was destroyed." << std::endl;
        break;
      }
    }
    
    std::cout << "\nEngine execution finished. Exiting clean." << std::endl;
    
    return 0; // Manager destructor automatically executes, freeing allocations!
  }

