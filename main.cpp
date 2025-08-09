#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <pthread.h>
#include <time.h>
#include <iostream>

using namespace sf;
using namespace std;

// Global variables
int ts = 47;
Vector2i offset(330, 30);
RenderWindow app(VideoMode(1500, 900), "Treasure Chase Multi-Player Game");

// Sprite paths
Texture t1, t2, t3, t4, t5, t6, t8, t9, t10, t11, t12;
Sprite grid, coin, coin2, coin3, screen, background, money, money2, money3, gem, gem2, gem3, p1wins, p2wins, draw;

Clock gameclock;

int maxTilesX = (app.getSize().x - offset.x) / ts;
int maxTilesY = (app.getSize().y - offset.y) / ts;


struct PlayerInfo {

    int Xcoord;
    int Ycoord;
    int score;

    Sprite* sprite; 
};

void updatePosition(PlayerInfo &player) {
    player.sprite->setPosition(player.Xcoord * ts + offset.x, player.Ycoord * ts + offset.y);
}

struct Item {

    int X, Y;  
    
    void updatePosition(Sprite& sprite) {
        sprite.setPosition(X * (ts-1) + offset.x, Y * (ts+1) + offset.y);
    }

};

// Creating Objects
Item itemArr[9];
PlayerInfo p1 = {0, 0, 0, NULL};
PlayerInfo p2 = {16, 16, 0, NULL};

void collectItem(PlayerInfo* player) {

    // Check if player collected the item
    for(int i = 0; i < 9; i++) {

        if (player->Xcoord == itemArr[i].X && player->Ycoord == itemArr[i].Y) {
            player->score += 10;

            itemArr[i].X = rand() % 16;  
            itemArr[i].Y = rand() % 16; 

            int spawned_item = rand() % 2;

            switch(i) {
                case 0: itemArr[i].updatePosition(coin); break;
                case 1: itemArr[i].updatePosition(coin2); break;
                case 2: itemArr[i].updatePosition(coin3); break;
                case 3: itemArr[i].updatePosition(money); break;
                case 4: itemArr[i].updatePosition(money2); break;
                case 5: itemArr[i].updatePosition(money3); break;
                case 6: itemArr[i].updatePosition(gem); break;
                case 7: itemArr[i].updatePosition(gem2); break;
                case 8: itemArr[i].updatePosition(gem3); break;
            }
        }
    }   

}

// Player 2
void* player2_func(void* arg) {

    PlayerInfo* player = (PlayerInfo*)arg;

    while (app.isOpen()) {
        
        if (Keyboard::isKeyPressed(Keyboard::A) && p2.Xcoord > 0) p2.Xcoord--;
        if (Keyboard::isKeyPressed(Keyboard::D) && p2.Xcoord + 8 < maxTilesX) p2.Xcoord++;
        if (Keyboard::isKeyPressed(Keyboard::W) && p2.Ycoord > 0) p2.Ycoord--;
        if (Keyboard::isKeyPressed(Keyboard::S) && p2.Ycoord + 2 < maxTilesY) p2.Ycoord++;    

        // Updating player position
        updatePosition(*player);

        // Checking if an item has been collected
        collectItem(player);   

        sleep(milliseconds(90)); 
    }

    pthread_exit(NULL);
}

// Player 1
void* player1_func(void* arg) {

    PlayerInfo* player = (PlayerInfo*)arg;

    while (app.isOpen()) {
        
        if (Keyboard::isKeyPressed(Keyboard::Left) && p1.Xcoord > 0) p1.Xcoord--;
        if (Keyboard::isKeyPressed(Keyboard::Right) && p1.Xcoord + 8 < maxTilesX) p1.Xcoord++;
        if (Keyboard::isKeyPressed(Keyboard::Up) && p1.Ycoord > 0) p1.Ycoord--;
        if (Keyboard::isKeyPressed(Keyboard::Down) && p1.Ycoord + 2 < maxTilesY) p1.Ycoord++;    

        // Updating player position
        updatePosition(*player);

        // Checking if an item has been collected
        collectItem(player);        

        sleep(milliseconds(90)); 
    }

    pthread_exit(NULL);
}

int main() {

    srand(time(0));

    // Loading textures
    t1.loadFromFile("sprites/grid.png");
    t2.loadFromFile("sprites/player1.png");
    t3.loadFromFile("sprites/player2.png");
    t4.loadFromFile("sprites/coin.png");
    t5.loadFromFile("sprites/screen.png");
    t6.loadFromFile("sprites/background.png");
    t8.loadFromFile("sprites/gem.png");
    t9.loadFromFile("sprites/moneybag.png");
    t10.loadFromFile("sprites/matchdrawn.png");
    t11.loadFromFile("sprites/player1wins.png");
    t12.loadFromFile("sprites/player2wins.png");

    // Initialize sprites
    grid = Sprite(t1);
    coin = Sprite(t4);
    coin2 = Sprite(t4);
    coin3 = Sprite(t4);
    screen = Sprite(t5);
    background = Sprite(t6);

    gem = Sprite(t8);
    gem2= Sprite(t8);
    gem3 = Sprite(t8);
    money = Sprite(t9);
    money2 = Sprite(t9);
    money3 = Sprite(t9);
    draw = Sprite(t10);
    p1wins = Sprite(t11);
    p2wins = Sprite(t12);

    // Center the grid background
    grid.setPosition(330, 30);

    // Initializing player sprites 
    Sprite player1(t2), player2(t3);
    p1.sprite = &player1;
    p2.sprite = &player2;

    // Item setup
    for (int i = 0; i < 9; i++) {

        // Ensuring items stay within the grid
        itemArr[i].X = rand() % 16;  
        itemArr[i].Y = rand() % 16;  

        switch (i) {
            case 0:
                itemArr[i].updatePosition(coin); break;
            case 1:
                itemArr[i].updatePosition(coin2); break;
            case 2:
                itemArr[i].updatePosition(coin3); break;
            case 3:
                itemArr[i].updatePosition(money); break;
            case 4:
                itemArr[i].updatePosition(money2); break;
            case 5:
                itemArr[i].updatePosition(money3); break;
            case 6:
                itemArr[i].updatePosition(gem); break;
            case 7:
                itemArr[i].updatePosition(gem2); break;
            case 8:
                itemArr[i].updatePosition(gem3); break;
        }
    }
    
    // Initial player positions
    updatePosition(p1);
    updatePosition(p2);

    // Loading font 
    Font font;
    font.loadFromFile("fonts/Calistoga-Regular.ttf");

    Text scoreText1, scoreText2, timer, winner, timeFont;

    // Score Board for Player 1
    scoreText1.setFont(font);
    scoreText1.setCharacterSize(40);
    scoreText1.setFillColor(Color::White);
    scoreText1.setPosition(145, 220);
    // Score Board for Player 2
    scoreText2.setFont(font);
    scoreText2.setCharacterSize(40);
    scoreText2.setFillColor(Color::White);
    scoreText2.setPosition(1285, 220);
    // Time String
    timeFont.setFont(font);
    timeFont.setCharacterSize(50);
    timeFont.setFillColor(Color::White);
    timeFont.setPosition(1200, 320);
    timeFont.setString("- TIME -");
    // Timer
    timer.setFont(font);
    timer.setCharacterSize(50);
    timer.setFillColor(Color::White);
    timer.setPosition(1275, 400);
    // Winning Board
    winner.setFont(font);
    winner.setCharacterSize(35);
    winner.setFillColor(Color::White);
    winner.setPosition(500, 710);

    // Create threads for each player
    pthread_t player1_thread, player2_thread;

    pthread_create(&player1_thread, NULL, player1_func, (void*)&p1);
    pthread_create(&player2_thread, NULL, player2_func, (void*)&p2);

    int count = 1;
    int seconds = 60;
    bool isVictory = false;
    Event e;

    while (app.isOpen()) {

        // Main screen
        if (count == 1) {
            app.clear();
            app.draw(screen);
            app.display();

            while (app.pollEvent(e)) {
                if (e.type == Event::Closed) app.close();
                if (e.type == Event::KeyPressed && e.key.code == Keyboard::Enter) count++;
            }
            continue;
        }

        // Time finished
        if (isVictory) {
            app.clear();

            // Player 1 Wins
            if(p1.score > p2.score) {
                app.draw(p1wins);
                winner.setString("Player: 1   |   Score: "+to_string(p1.score));
            }
            // Player 2 Wins
            else if(p2.score > p1.score) {
                app.draw(p2wins);
                winner.setString("Player: 2   |   Score: "+to_string(p2.score));
            }
            // Match Drawn
            else
                app.draw(draw);

            app.draw(winner);
            app.display();
            
            while (app.pollEvent(e)) {
                if (e.type == Event::Closed) app.close();
            }
            continue;
        }

        // Updating Time
        Time elapsed = gameclock.getElapsedTime();
        if (elapsed.asSeconds() >= 1.0f) {
            seconds -= 1; 
            gameclock.restart(); 
        }

        // Death Seconds
        if(seconds <= 5) {
            timer.setCharacterSize(55);
            timer.setFillColor(Color::Red);
        }

        if(seconds == 0) {
            isVictory = true;
            continue;
        }

        while (app.pollEvent(e)) {
            if (e.type == Event::Closed) app.close();
        }

        // Update score text
        scoreText1.setString(to_string(p1.score));
        scoreText2.setString(to_string(p2.score));

        timer.setString(to_string(seconds));

        // Draw everything
        app.clear();

        app.draw(background);
        app.draw(grid);
        app.draw(*p1.sprite);
        app.draw(*p2.sprite);
        app.draw(coin);
        app.draw(coin2);
        app.draw(coin3);
        app.draw(gem);
        app.draw(gem2);
        app.draw(gem3);
        app.draw(money);
        app.draw(money2);
        app.draw(money3);
        app.draw(scoreText1);
        app.draw(scoreText2);
        app.draw(timer);
        app.draw(timeFont);

        app.display();
    }

    // Join threads before exiting
    pthread_join(player1_thread, NULL);
    pthread_join(player2_thread, NULL);

    return 0;
}