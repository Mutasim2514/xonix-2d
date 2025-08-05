#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <time.h>
#include <ctime>
#include <cmath>
#include <fstream>
#include <string>

using namespace std;
using namespace sf;


int difficulty = 1;
double enemy_velocity = 1;
bool multiplayer = 0;
const int M = 40;
const int N = 40;
int grid[M][N] = {0};
int ts = 18;
int enemyCount = 1;
string scoretime;

struct Enemy
{
    int x, y, dx, dy;
    int oldDx = 0;
    int oldDy = 0;
    bool patterns_state;
    float patternTimer;
    int patternType;
    int x_initial, y_initial;
    float angle;
    bool isAlive;
    
    Enemy()
    {
        x = N*ts/2; y = M*ts/2;
        dx = 4 - rand() % 8;
        dy = 4 - rand() % 8;
        if (dx == 0) dx = 1;
        if (dy == 0) dy = 1;
        patterns_state = false;
        patternTimer = 0;
        patternType = rand() % 3; // 0 for zigzag, 1 for circular, 2 for spiral
        x_initial = x;
        y_initial = y;
        angle = 0;
        isAlive = true;
    }

    void move()
    {
        if (!isAlive) return; // Skip movement if enemy is noob
        
        if (grid[y/ts][x/ts] != 0) {
            spawnSafely();
            return; 
        }
        
        if (!patterns_state)
        {
            x += dx;
            if ((grid[y/ts][x/ts] == 1) || (grid[y/ts][x/ts] == 4) || (grid[y/ts][x/ts] == 5))
            {
                dx = -dx;
                x += dx * enemy_velocity;
            }
            
            y += dy;
            if ((grid[y/ts][x/ts] == 1) || (grid[y/ts][x/ts] == 4) || (grid[y/ts][x/ts] == 5))
            {
                dy = -dy;
                y += dy * enemy_velocity;
            }
        }
        else
        {
            if (patternType == 0)
            {
                zigzagMovement();
            }
            else if (patternType == 1)
            {
                circularMovement();
            }
            else if (patternType == 2)
            {
                spiralMovement();
            }
        }
    }
    
    //  find safe location to born (not Pakistan)
    void spawnSafely()
    {
        const int max_PosS = (M-6) * (N-6); // maximum possible positions
        int valisPosX[max_PosS];
        int valisPosY[max_PosS];
        int positionCount = 0;
        
        // Find all valid spawn positions in the central area of the grid
        // Avoiding edges _ margin of 3 tiles
        for (int j = 3; j < M-3; j++) {
            for (int i = 3; i < N-3; i++) {
                if (grid[j][i] == 0) {
                    valisPosX[positionCount] = i;
                    valisPosY[positionCount] = j;
                    positionCount++;
                }
            }
        }
        
        // If found ,valid positions, choose one randomly
        if (positionCount > 0 && difficulty==4) {
            int randIndex = rand() % positionCount;

            x = valisPosX[randIndex] * ts + ts/2;
            y = valisPosY[randIndex] * ts + ts/2;
            

            dx = 4 - rand() % 8;
            dy = 4 - rand() % 8;
            if (dx == 0) dx = 1;
            if (dy == 0) dy = 1;
            
            // Reset pattern variables
            x_initial = x;
            y_initial = y;
            angle = 0;
            
            cout << "\nEnemy respawned at (" << y/ts << "," << x/ts << ")\n";
        } else {
            // No safe positions found, just randomize direction
            dx = 4 - rand() % 8;
            dy = 4 - rand() % 8;
            if (dx == 0) dx = 1;
            if (dy == 0) dy = 1;
        }
    }

    void zigzagMovement()
    {
        patternTimer += 0.02f;
        if (patternTimer > 1.0f)
        {
            dx = -dx;
            patternTimer = 0;
        }
        int newX = x + dx;
        int newY = y + dy;

        // Check if position is valid
        if (newX/ts >= 0 && newX/ts < N && newY/ts >= 0 && newY/ts < M) {
            if ((grid[newY/ts][newX/ts] == 1) || (grid[newY/ts][newX/ts] == 4) || (grid[newY/ts][newX/ts] == 5)) {
                dx = -dx;
                newX = x + dx;
                if ((grid[newY/ts][newX/ts] == 1) || (grid[newY/ts][newX/ts] == 4) || (grid[newY/ts][newX/ts] == 5)) {
                    dy = -dy;
                    newY = y + dy;
                }
            }
        } else {
            if (newX/ts < 0 || newX/ts >= N) dx = -dx;
            if (newY/ts < 0 || newY/ts >= M) dy = -dy;
            newX = x + dx;
            newY = y + dy;
        }
        x = newX;
        y = newY;
    }
    void circularMovement()
    {
        angle += 0.05f;
        float radius = 50.0f;
        int oldX = x;
        int oldY = y;
        int newX = x_initial + radius * cos(angle);
        int newY = y_initial + radius * sin(angle);
        if (newX/ts >= 0 && newX/ts < N && newY/ts >= 0 && newY/ts < M && 
            grid[newY/ts][newX/ts] == 0) {  // Only move if it's in uncaptured territory
            x = newX;
            y = newY;
        } else {
            angle = angle + 3.14159f;
            x = oldX;
            y = oldY;
        }
    }
    

    void spiralMovement()
    {
        angle += 0.02f;
        float spiralPhase = fmod(angle, 12.0f);
        float phase_normalized = spiralPhase / 12.0f;
        float radius = 10.0f + 50.0f * sin(phase_normalized * 3.14159f);
        
        int oldX = x;
        int oldY = y;
        
        int newX = x_initial + radius * cos(angle * 1.5f);
        int newY = y_initial + radius * sin(angle * 1.5f);
        
        if (newX/ts >= 0 && newX/ts < N && newY/ts >= 0 && newY/ts < M && 
            grid[newY/ts][newX/ts] == 0) {
            x = newX;
            y = newY;
        } else {
            angle = angle + 3.14159f;
            x = oldX;
            y = oldY;
        }
    }

    void switchToPattern()
    {
        patterns_state = true;
        x_initial = x;
        y_initial = y;
        angle = 0;
    }
    
    void switchToRegular()
    {
        patterns_state = false;
    }
};

bool enemyTrapped(int enemyX, int enemyY) {
    const int trap_size = 5;
    const int max_area = trap_size * trap_size;

    int gridX = enemyX / ts;
    int gridY = enemyY / ts;

    int tempGrid[M][N] = {0};
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1 || grid[i][j] == 4 || grid[i][j] == 5)
                tempGrid[i][j] = 1;
        }
    }

    int Qy[M*N], Qx[M*N];
    int visitedY[M*N], visitedX[M*N];
    int qFront = 0, qBack = 0, vCount = 0;

    Qy[qBack] = gridY;
    Qx[qBack] = gridX;
    qBack++;
    tempGrid[gridY][gridX] = 2;

    int area = 0;

    while (qFront < qBack) {
        int y = Qy[qFront];
        int x = Qx[qFront];
        qFront++;
        area++;

        visitedY[vCount] = y;
        visitedX[vCount] = x;
        vCount++;

        if (area > max_area) return false;

        if (y > 0 && tempGrid[y-1][x] == 0) {
            tempGrid[y-1][x] = 2;
            Qy[qBack] = y-1;
            Qx[qBack] = x;
            qBack++;
        }
        if (y < M-1 && tempGrid[y+1][x] == 0) {
            tempGrid[y+1][x] = 2;
            Qy[qBack] = y+1;
            Qx[qBack] = x;
            qBack++;
        }
        if (x > 0 && tempGrid[y][x-1] == 0) {
            tempGrid[y][x-1] = 2;
            Qy[qBack] = y;
            Qx[qBack] = x-1;
            qBack++;
        }
        if (x < N-1 && tempGrid[y][x+1] == 0) {
            tempGrid[y][x+1] = 2;
            Qy[qBack] = y;
            Qx[qBack] = x+1;
            qBack++;
        }
    }

    // Fill area if trapped
    if (area <= max_area) {
        for (int i = 0; i < vCount; i++) {
            grid[visitedY[i]][visitedX[i]] = 1;
        }
        return true;
    }

    return false;
}




//Jesse: Yo, this function name is weird. What's it do?
//Walter: It's a flood fill algorithm, Jesse. It recursively marks connected areas.
void drop(int y, int x)
{
    if (grid[y][x] == 0) grid[y][x] = -1;
    if (grid[y - 1][x] == 0) drop(y - 1, x);
    if (grid[y + 1][x] == 0) drop(y + 1, x);
    if (grid[y][x - 1] == 0) drop(y, x - 1);
    if (grid[y][x + 1] == 0) drop(y, x + 1);
}

bool gridfilled(){
  bool is_complete = 0;
  int completed = 0;

  for(int i = 0; i < M; i++) {
    for(int j = 0; j < N; j++) {
      if(grid[i][j] != 0){
        completed += 1;
      }
    }
  }

  if(completed == ((M * N))) {
    is_complete = 1;
  }

  return is_complete;
}

// Format time as MM:SS
std::string formatTime(float seconds)
{
    if (std::isnan(seconds) || seconds < 0) {
        scoretime = "00:00";
        return scoretime;
    }

    int t_seconds = static_cast<int>(seconds);
    int minutes = t_seconds / 60;
    int remainingSeconds = t_seconds % 60;
    
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << minutes << ":"
       << std::setfill('0') << std::setw(2) << remainingSeconds;

    scoretime = ss.str();
    return scoretime;
}




//Walter: This function updates the high score file with precise ordering.
//Jesse: Yo, it's like a leaderboard for how badass you are!
void updatehighcores(int newScore) {
    int scores[6];
    string times[6]; //"09:47"
    int count = 0;

    ifstream inFile("score.txt");
    string temp;
    getline(inFile, temp);

    while (count < 5 && inFile >> scores[count]) {
        getline(inFile, times[count]);
        if (!times[count].empty() && times[count][0] == ' ') {
            times[count] = times[count].substr(1);
        }
        count++;
    }
    inFile.close();

    // Shift scores to insert newScore
    int i=0;
    for (i = count; i > 0 && scores[i - 1] < newScore; i--) {
        scores[i] = scores[i - 1];
        times[i] = times[i - 1];
    }

    if (i < 5) {
        scores[i] = newScore;
        times[i] = scoretime;

        if (count < 5) count++;
    }

    ofstream outFile("score.txt");
    outFile << "High scores\n";
    for (int j = 0; j < count; j++) {
        outFile << scores[j] << " - " << times[j] << endl;
    }
    outFile.close();
}

int getTopScore() {
    ifstream file("score.txt");
    string line;
    int score = 0;

    if (file.is_open()) {
        getline(file, line); //skip the first line
        
        if (getline(file, line)) {
            size_t pos = line.find(" - ");
            if (pos != string::npos) {
                score = stoi(line.substr(0, pos));
            }
        }

        file.close();
    }
    return score;
}



//Walter: This menu allows users to select appropriate difficulty settings.
//Jesse: Yeah, like how pure the meth is! From street grade to Heisenberg quality!
void difficultyselectmenu(RenderWindow &window){
    Font customFont;
    if (!customFont.loadFromFile("Arial.ttf")){
        cerr<<"Failed to load Arial.ttf!"<<endl;
        return;
    }

    RectangleShape easyButton(Vector2f(300, 60));
    easyButton.setPosition((window.getSize().x - easyButton.getSize().x)/2, M*ts/3);
    easyButton.setFillColor(Color::Magenta);

    Text easyText("Newbie", customFont, 25);
    easyText.setFillColor(Color::Black);
    easyText.setPosition(easyButton.getPosition().x + (easyButton.getSize().x - easyText.getLocalBounds().width) / 2,
    easyButton.getPosition().y + (easyButton.getSize().y - easyText.getLocalBounds().height)/2);

    RectangleShape mediumButton(Vector2f(300, 60));
    mediumButton.setPosition((window.getSize().x - mediumButton.getSize().x)/2, M*ts/3+80);
    mediumButton.setFillColor(Color::Green);

    Text mediumText("Amateur", customFont, 25);
    mediumText.setFillColor(Color::Black);
    mediumText.setPosition(mediumButton.getPosition().x + (mediumButton.getSize().x - mediumText.getLocalBounds().width) / 2, 
                           mediumButton.getPosition().y + (mediumButton.getSize().y - mediumText.getLocalBounds().height) / 2);

    RectangleShape hardButton(Vector2f(300, 60));
    hardButton.setPosition((window.getSize().x - hardButton.getSize().x)/2, M*ts/3+160);
    hardButton.setFillColor(Color::Yellow);

    Text hardText("Veteran", customFont, 25);
    hardText.setFillColor(Color::Black);
    hardText.setPosition(hardButton.getPosition().x + (hardButton.getSize().x - hardText.getLocalBounds().width) / 2, 
                         hardButton.getPosition().y + (hardButton.getSize().y - hardText.getLocalBounds().height) / 2);

    RectangleShape ultraButton(Vector2f(300, 60));
    ultraButton.setPosition((window.getSize().x - ultraButton.getSize().x)/2, M*ts/3+240);
    ultraButton.setFillColor(Color::Red);

    Text ultraText("Hell Dweller", customFont, 25);
    ultraText.setFillColor(Color::Black);
    ultraText.setPosition(ultraButton.getPosition().x + (ultraButton.getSize().x - ultraText.getLocalBounds().width) / 2, 
                          ultraButton.getPosition().y + (ultraButton.getSize().y - ultraText.getLocalBounds().height) / 2);

    while(window.isOpen()){
        Event e;
        while(window.pollEvent(e)){
            if(e.type==Event::Closed)
                window.close();

            if(e.type==Event::MouseButtonPressed){
                Vector2i mP=Mouse::getPosition(window);

                if(easyButton.getGlobalBounds().contains(mP.x, mP.y)){
                    difficulty=1;
                    cout<<"\033[32m\nYo, Mr. White! We're throwin' out the difficulty level, check it: "<<difficulty<<"\033[0m"<<endl<<endl;

                    enemyCount=2*difficulty;
                    return;
                }
                if(mediumButton.getGlobalBounds().contains(mP.x, mP.y)){
                    difficulty=2;
                    cout<<"\033[32m\nYo, Mr. White! We're throwin' out the difficulty level, check it: "<<difficulty<<"\033[0m"<<endl<<endl;
                    enemyCount=2*difficulty;
                    return;
                }
                if(hardButton.getGlobalBounds().contains(mP.x, mP.y)){
                    difficulty = 3;
                    cout<<"\033[32m\nYo, Mr. White! We're throwin' out the difficulty level, check it: "<<difficulty<<"\033[0m"<<endl<<endl;
                    enemyCount=2*difficulty;
                    return;
                }
                if(ultraButton.getGlobalBounds().contains(mP.x, mP.y)){
                    difficulty = 4;
                    cout<<"\033[32m\nYo, Mr. White! We're throwin' out the difficulty level, check it: 4\033[0m"<<endl<<endl;
                    enemyCount=2;
                    return;
                }
            }
        }

        window.clear(Color::Black);
        window.draw(easyButton); window.draw(easyText);
        window.draw(mediumButton); window.draw(mediumText);
        window.draw(hardButton); window.draw(hardText);
        window.draw(ultraButton); window.draw(ultraText);
        window.display();
    }
}


//Jesse: So how many players we letting in on this action?
//Walter: The game supports both single and cooperative play modes.
void playersselectmenu(RenderWindow &window){
    Font customFont;
    if(!customFont.loadFromFile("Arial.ttf")){
      cerr<<"Failed to load Arial.ttf!"<<endl;
      return;
    }


RectangleShape oneButton(Vector2f(300, 60));
oneButton.setPosition((window.getSize().x - oneButton.getSize().x) / 2, M * ts / 3);
oneButton.setFillColor(Color::White);

Text oneText("Single Player", customFont, 25);
oneText.setFillColor(Color::Black);
oneText.setPosition(oneButton.getPosition().x + (oneButton.getSize().x - oneText.getLocalBounds().width)/2, M*ts/3+10);

RectangleShape twoButton(Vector2f(300, 60));
twoButton.setPosition((window.getSize().x - twoButton.getSize().x)/2, M*ts/3+80);
twoButton.setFillColor(Color::Green);

Text twoText("Mingle Players", customFont, 25);
twoText.setFillColor(Color::Black);
twoText.setPosition(twoButton.getPosition().x + (twoButton.getSize().x - twoText.getLocalBounds().width) / 2, M*ts/3+90);


    while(window.isOpen()){
        Event e;
        while(window.pollEvent(e)){
            if(e.type==Event::Closed)
                window.close();
            if(e.type==Event::MouseButtonPressed){
                Vector2i mP=Mouse::getPosition(window);

                if(oneButton.getGlobalBounds().contains(mP.x, mP.y)){
                    multiplayer=0;
                    return;
                }
                if(twoButton.getGlobalBounds().contains(mP.x, mP.y)){
                    multiplayer=1;
                    cout<<"\033[32m\nPinkman and White, we're gonna rock man!\033[0m"<<endl<<endl;
                    return;
                }
            }
        }

        window.clear(Color::Black);
        window.draw(oneButton); window.draw(oneText);
        window.draw(twoButton); window.draw(twoText);
        window.display();
    }
}




//Jesse: Yo, this is where the real magic happens! Start menu, bitch!
//Walter: This function initializes the game interface and presents options to the user.
bool startMenu(RenderWindow &window)
{
    bool gameStarted=false;
    Font customFont;

    if(!customFont.loadFromFile("Arial.ttf")){
        cerr<<"Failed to load Font.ttf!"<<endl;
        return false;
    }

    int highScore=getTopScore();

    Text highScoreText;
    highScoreText.setFont(customFont);
    highScoreText.setString("High Score: "+to_string(highScore));
    highScoreText.setCharacterSize(30);
    highScoreText.setFillColor(Color::White);
    highScoreText.setPosition((window.getSize().x - highScoreText.getGlobalBounds().width)/2, M*ts/3 - 80);

    RectangleShape startButton(Vector2f(300, 60));
    startButton.setPosition((window.getSize().x - startButton.getSize().x)/2, M*ts/3);
    startButton.setFillColor(Color::Green);

    Text startText("Start Game", customFont, 25);
    startText.setFillColor(Color::Black);
    startText.setPosition(startButton.getPosition().x +80, M*ts/3+10);

    RectangleShape optionsButton(Vector2f(300, 60));
    optionsButton.setPosition((window.getSize().x - optionsButton.getSize().x)/2, M*ts/3+80);
    optionsButton.setFillColor(Color::Yellow);

    Text optionsText("Set Difficulty ", customFont, 25);
    optionsText.setFillColor(Color::Black);
    optionsText.setPosition(optionsButton.getPosition().x/2 + 185, M*ts/3+90);

    RectangleShape playersButton(Vector2f(300, 60));
    playersButton.setPosition((window.getSize().x - playersButton.getSize().x)/2, M*ts/3+160);
    playersButton.setFillColor(Color::Magenta);

    Text playersText("Players 1/2", customFont, 25);
    playersText.setFillColor(Color::Black);
    playersText.setPosition(playersButton.getPosition().x +85, M*ts/3+170);

    RectangleShape quitButton(Vector2f(300, 60));
    quitButton.setPosition((window.getSize().x - quitButton.getSize().x)/2, M*ts/3+240);
    quitButton.setFillColor(Color::Red);

    Text quitText("Quit", customFont, 25);
    quitText.setFillColor(Color::Black);
    quitText.setPosition(quitButton.getPosition().x +120, M*ts/3+250);

        while(window.isOpen() && !gameStarted){
        Event e;
        while(window.pollEvent(e)){
            if(e.type==Event::Closed)
                window.close();
            if(e.type==Event::MouseButtonPressed){
                Vector2i mP=Mouse::getPosition(window);
                if(startButton.getGlobalBounds().contains(mP.x, mP.y)){
                    gameStarted=true;
                }
                else if(quitButton.getGlobalBounds().contains(mP.x, mP.y)){
                    window.close();
                }
                else if(optionsButton.getGlobalBounds().contains(mP.x, mP.y)){
                    difficultyselectmenu(window);
                }
                else if(playersButton.getGlobalBounds().contains(mP.x, mP.y)){
                    playersselectmenu(window);
                }
            }
        }

        window.clear(Color::Black);

        window.draw(highScoreText);
        window.draw(startButton);
        window.draw(optionsButton);
        window.draw(playersButton);
        window.draw(quitButton);
        window.draw(startText);
        window.draw(optionsText);
        window.draw(playersText);
        window.draw(quitText);

        window.display();
    }

    return gameStarted;
}




//Walter: The end menu provides options after game completion.
//Jesse: Like what to do after we finish a batch, yo!
bool endMenu(RenderWindow &window){
    bool restarted = false;
    Font customFont;

    // Load text font
    if(!customFont.loadFromFile("Arial.ttf")){
        cerr<<"Failed to load Font.ttf!"<<endl;
        return false;
    }

// Let's go again! Another cook!
RectangleShape restartButton(Vector2f(300, 60));
restartButton.setPosition((window.getSize().x - restartButton.getSize().x)/2, M*ts/3);
restartButton.setFillColor(Color::Green);

Text restartText("Restart Game", customFont, 25);
restartText.setFillColor(Color::Black);
restartText.setPosition(restartButton.getPosition().x +70, M*ts/3+10);


//Walter: Sometimes it's best to quit while you're ahead.
//Jesse: Yo, Mr. White, I ain't quitting nothing!
RectangleShape quitButton(Vector2f(300, 60));
quitButton.setPosition((window.getSize().x - quitButton.getSize().x)/2, M*ts/3+80);
quitButton.setFillColor(Color::Red);

Text quitText("Quit", customFont, 25);
quitText.setFillColor(Color::Black);
quitText.setPosition(quitButton.getPosition().x +100, M*ts/3+90);

    while(window.isOpen() && !restarted){
    Event e;
    while(window.pollEvent(e)){
        if(e.type==Event::Closed)
            window.close();
        if(e.type==Event::MouseButtonPressed){
            Vector2f mP=window.mapPixelToCoords(Mouse::getPosition(window));
            if(restartButton.getGlobalBounds().contains(mP.x, mP.y)){
                restarted=true;
                cout<<"\033[36m\nThe game has been restarted.\033[0m\n"<<endl;
            }
            else if(quitButton.getGlobalBounds().contains(mP)){
                window.close();
            }
        }
    }

    window.clear(Color::Black);

    window.draw(restartButton);
    window.draw(quitButton);
    window.draw(restartText);
    window.draw(quitText);
    window.display();
}




return restarted;
}

Enemy a[100];
int treshold=1, bonus_count=0, reward_crit=10;

bool handlePlayerTrail(int coord_x, int coord_y, int& dx, int& dy, int trailVal, int& conqueredCount, int &prev_conquered, int &score, Sound& sound)
{

    if (grid[coord_y][coord_x] == 1 || grid[coord_y][coord_x] == 4 || grid[coord_y][coord_x] == 5)
    {

        bool hadTrail = false;
        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
                if (grid[i][j] == trailVal) { hadTrail = true; break; }
        
        if (!hadTrail) return false;
        
        dx = dy = 0;
        

        int temp_grid[M][N];
        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
                temp_grid[i][j] = grid[i][j];
        
        //Walter: This removes enemies from captured areas.
        //Jesse: Like flushing out Tuco's guys from our territory!
        for (int i = 0; i < enemyCount; i++)
            drop(a[i].y / ts, a[i].x / ts);

        int newcon = 0;
        bool soundPlayed = false;
        int territoryType = (trailVal == 2) ? 5 : 4;

        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
            {
                if (grid[i][j] == -1) grid[i][j] = 0;
                else {
                    if (temp_grid[i][j] == trailVal) newcon++;

                    if ((temp_grid[i][j] == 0 || temp_grid[i][j] == trailVal) && !soundPlayed)
                    {
                        sound.play();
                        soundPlayed = true;
                    }

                    if (temp_grid[i][j] == 0 || temp_grid[i][j] == trailVal)
                        grid[i][j] = territoryType;
                }
            }
        conqueredCount += newcon;
        if(newcon>0){
          if(conqueredCount < reward_crit) {
            score += conqueredCount * treshold;
          } else {
            score += conqueredCount * (treshold * 2);
            bonus_count++;
            }
          if(bonus_count == 3) reward_crit = 5;
          if(bonus_count == 5) treshold = 4;
          }
          prev_conquered=conqueredCount;
          cout<<"Score per tile:"<<treshold<<endl;
        return true;
    }
    return false;
}

int powerUp = 0, powerUp1=0, powerUp2=0;
int n = 0, n1=0, n2=0;
bool freeze = false;      
time_t coldPhase = 0;     

void activatePowerup(int& powerUp){
for(int i = 0; i < 100; i++){
a[i].dy = 0; 
a[i].dx = 0;}
}

int unfreeze(int& powerUp) {
for (int i = 0; i < 100; i++) {
a[i].dx = a[i].oldDx; 
a[i].dy = a[i].oldDy;
}
powerUp -= 1;
return powerUp;
}



int main()
{
    
    // Sound setup
    SoundBuffer buffer;
    Sound sound;
    Music backgroundmusic;
    if(!backgroundmusic.openFromFile("BG.mp3"))
    backgroundmusic.setLoop(true);
    backgroundmusic.setVolume(50);
    backgroundmusic.play();

    if(!buffer.loadFromFile("ac.mp3")){
      cerr<<"Could not load sound\n";
    }
    else{
      sound.setBuffer(buffer);
    }

    Music fice;
    if(!fice.openFromFile("ice.mp3"))
    fice.setLoop(true);
    fice.setVolume(50);

    if(!buffer.loadFromFile("ac.mp3")){
      cerr<<"Could not load sound\n";
    }
    else{
      sound.setBuffer(buffer);
    }

    srand(time(0));
    

    if(difficulty<4) enemyCount*=2;
    cout<<"\033[32m\nYo, Player! We're throwin' out the difficulty level, check it: "<<difficulty<<"\033[0m"<<endl<<endl;
    cout<<"\033[1;33mThe enemy count's climbing. We're at: "<<enemyCount<<". Keep your eyes on the bigger picture.\033[0m"<<endl<<endl;
    
    // Window creation
    RenderWindow window(VideoMode(N * ts, M * ts), "Breaking Xonix !");
    window.setFramerateLimit(60);
    
    // Loading visual assets
    Texture t1, t2, t3, i1, i2, i3, i4;
    t1.loadFromFile("images/tiles.png");
    t2.loadFromFile("images/gameover.png");
    t3.loadFromFile("images/enemy.png");
    i1.loadFromFile("images/pw.png");
    i2.loadFromFile("images/p1w.png");
    i3.loadFromFile("images/p2w.png");
    i4.loadFromFile("images/d.png");
    
    // Setting up sprites
    Sprite sTile(t1), sGameover(t2), sEnemy(t3);
    Sprite si1(i1), si2(i2), si3(i3), si4(i4);
    sGameover.setPosition(100, 100);
    si1.setPosition(100, 100);
    si2.setPosition(100, 100);
    si3.setPosition(100, 100);
    si4.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);
    
    // Font for displaying time
    Font font;
    bool fontLoaded = font.loadFromFile("Arial.ttf");
    
    Text timeText;
    if (fontLoaded) {
        timeText.setFont(font);
        timeText.setCharacterSize(24);
        timeText.setFillColor(Color::White);
        timeText.setStyle(Text::Bold);
        timeText.setPosition(18*1 , M * ts - 18 * 1.5);
    }
    
    bool Game = true;
    int temp = 0;
    bool single_Won=0, multi_Won=0, p1_Won=0, p2_Won=0;

    // Setting the boundaries
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (i == 0 || j == 0 || i == M - 1 || j == N - 1)
                grid[i][j] = 1;

    // Display start menu
    if(!startMenu(window))
    {
        return 0; // Exit if the user quits
    }

    // Timers and game variables
    float timer = 0, delay = 0.07;
    float enemy_velocity = 1.0;
    float gameTimer = 0;
    bool patternActive = false;
    float trap_check_timer = 0;
    float trap_check_delay = 0.5;
    bool alreadyGiven = false;
    Clock clock;
    Clock gameClock;

    // Single player game
    if(multiplayer == 0) {
        int x = N/2, y = 0, dx = 0, dy = 0;
        int treshold = 1, bonus_count = 0, reward_crit = 10;
        int score = 0;
        int conqueredCount = 0;
        int prev_conquered = 0;
        int i = 0, j = 0, k = 0, l = 0;
        int powerup[5]={0};

        while(window.isOpen())
        {
            single_Won=0;
            float time = clock.getElapsedTime().asSeconds();
            clock.restart();
            timer += time;
            enemy_velocity += 1;


            
            gameTimer = gameClock.getElapsedTime().asSeconds();
            trap_check_timer += time;
            
            if (!patternActive && gameTimer >= 30.0f)
            {
                patternActive = true;
                

                int patternedEnemies = enemyCount / 3;
                if (patternedEnemies < 1) patternedEnemies = 1;
                

                for (int i = 0; i < patternedEnemies; i++)
                {
                    a[i].switchToPattern();
                }
                
                cout<<"\033[1;36mSome enemies are getting smarter with their patterns now!\033[0m"<<endl;
            }
            
            // Check if enemies are trapped in small areas
            if (trap_check_timer > trap_check_delay) {
                trap_check_timer = 0;
                
                for (int i = 0; i < enemyCount; i++) {
                    if (a[i].isAlive && enemyTrapped(a[i].x, a[i].y)) {
                        a[i].isAlive = false;
                        cout<<"\033[1;32mTrapped an enemy in a tight space.\033[0m"<<endl;
                        score += 50;
                    }
                }
            }

            static time_t enemyincrement = std::time(0);
            if(difficulty == 4 && std::difftime(std::time(0), enemyincrement) >= 20){
                enemyCount += 2;
                cout<<"\n\033[1;31mThe enemies just keep stackin' up, man! It's like they're multiplying: "<<enemyCount<<"\033[0m"<<endl<<endl;
                enemyincrement = std::time(0);
            }
            
            // Event handling
            Event e;
            while(window.pollEvent(e))
            {
                if(e.type == Event::Closed) window.close();
                if(e.type == Event::KeyPressed)
                    if(e.key.code == Keyboard::Escape){
                        for(int i = 1; i < M-1; i++)
                            for (int j = 1; j < N-1; j++)
                                grid[i][j] = 0;
                        x = 10;
                        y = 0;
                        Game = true;

                        gameClock.restart();
                        gameTimer = 0;
                        patternActive = false;
                        
                        for (int i = 0; i < enemyCount; i++)
                        {
                            a[i].patterns_state = false;
                            a[i].isAlive = true;
                        }
                    }
            }

          // POWER-UP THINGY FOR SINGLE PLAYER  
          int const pre_score=score;
          alreadyGiven = false;

          for(int i=0; i<n; i++) {
            if(abs(score - powerup[i]) <= 3) {
              alreadyGiven = true;
              break;
            }
          }

          if(!alreadyGiven && n < 5 && (abs(score - 50) <= 3 || abs(score - (70 + 30 * n)) <= 3)) {
            powerup[n] = score;
            powerUp += 1;
            cout << "\n\033[1;31mYou've acquired a time freezing powerup :D , you have \033[0m" << powerUp << "\033[1;31m Power Ups. \033[0m\n";
            n += 1;
          }

          if(powerUp>0){             
            if (Keyboard::isKeyPressed(Keyboard::Space) && powerUp > 0 && std::difftime(std::time(0), enemyincrement) >= 3 && freeze == 0) {
              for(int i = 0; i < 100; i++)
                {a[i].oldDx = a[i].dx;
                a[i].oldDy = a[i].dy;}
      
                activatePowerup(powerUp);        // Freeze enemies
                freeze = true;
                fice.play();
                coldPhase = std::time(0);      // Start freeze timer
                enemyincrement = coldPhase;}   // Update cooldown 
      
                if (freeze == 1 && std::difftime(std::time(0), coldPhase) >= 3) {
                  unfreeze(powerUp);
                  
                  
                  freeze = false;}}



            if(Keyboard::isKeyPressed(Keyboard::Left)) {
                dx = -1; dy = 0;
            }
            if(Keyboard::isKeyPressed(Keyboard::Right)) {
                dx = 1; dy = 0;
            }
            if(Keyboard::isKeyPressed(Keyboard::Up)) {
                dx = 0; dy = -1;
            }
            if(Keyboard::isKeyPressed(Keyboard::Down)) {
                dx = 0; dy = 1;
            }

            if (!Game) continue;

            // Move the player according to delay timing
            if (timer > delay)
            {

                int prev_x = x;
                int prev_y = y;

                x += dx;
                y += dy;

                if (x < 0) x = 0;
                if (x > N - 1) x = N - 1;
                if (y < 0) y = 0;
                if (y > M - 1) y = M - 1;
                

                if (prev_x != x || prev_y != y) {
                    if (prev_x > x) l += 1;      // Left movement
                    else if (prev_x < x) j += 1; // Right movement
                    if (prev_y > y) i += 1;      // Up movement (screen coordinates)
                    else if (prev_y < y) k += 1; // Down movement
                }


                if (grid[y][x] == 2) Game = false;
                if (grid[y][x] == 0) grid[y][x] = 2;
                timer = 0;
            }

            if(gridfilled()){
                cout<<"\033[1;31m\n\nHehehe... You won, amigo!\nGrid's all filled up!\n\033[0m";
                single_Won=1;
                Game = 0;
            }


            for (int i = 0; i < enemyCount; i++) {
                if (a[i].isAlive) {
                    a[i].move();
                }
            }
            if (grid[y][x] == 1)
            {
                dx = dy = 0;

                // Drop flood fill from each alive enemy position
                for (int i = 0; i < enemyCount; i++) {
                    if (a[i].isAlive) {
                        drop(a[i].y / ts, a[i].x / ts);
                    }
                }

                int newcon = 0;
                bool soundPlayed = false;

                // Process the grid after flood fill
                for (int i = 0; i < M; i++)
                    for (int j = 0; j < N; j++)
                    {
                        if (grid[i][j] == -1) grid[i][j] = 0;
                        else {
                            if (grid[i][j] == 2) newcon++;

                            // click sound
                            if (grid[i][j] == 0 && !soundPlayed)
                            {
                                sound.play();
                                soundPlayed = true;
                            }

                            grid[i][j] = 1;
                        }
                    }
                
                conqueredCount += newcon;
                
                if(newcon > 0){
                    if(conqueredCount < reward_crit) {
                        score += conqueredCount * treshold;
                    } else {
                        score += conqueredCount * (treshold * 2);
                        bonus_count++;
                    }

                    if(bonus_count == 3) reward_crit = 5;
                    if(bonus_count == 5) treshold = 4;
                }
                
                prev_conquered = conqueredCount;
            }

            // If enemy hits player trail, game over
            for (int i = 0; i < enemyCount; i++)
                if (a[i].isAlive && grid[a[i].y / ts][a[i].x / ts] == 2) Game = false;

            // Draw the game
            if(!freeze)window.clear(Color(25, 25, 50)); 
            else {window.clear(Color(130, 222, 255)); }
            // Draw the grid
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                {
                    if (grid[i][j] == 0) continue;
                    if (grid[i][j] == 1) sTile.setTextureRect(IntRect(0, 0, ts, ts));
                    if (grid[i][j] == 2) sTile.setTextureRect(IntRect(54, 0, ts, ts));
                    sTile.setPosition(j * ts, i * ts);
                    window.draw(sTile);
                }

            // Draw the player
            sTile.setTextureRect(IntRect(36, 0, ts, ts));
            sTile.setPosition(x * ts, y * ts);
            window.draw(sTile);

            // Draw only alive enemies with different rotation speeds based on movement pattern
            for (int i = 0; i < enemyCount; i++)
            {
                if (a[i].isAlive) {
                    if (a[i].patterns_state) {
                        sEnemy.rotate(50);
                    } else {
                        sEnemy.rotate(5);
                    }
                    sEnemy.setPosition(a[i].x, a[i].y);
                    window.draw(sEnemy);
                }
            }
            

            if (fontLoaded) {
                timeText.setString("Time: " + formatTime(gameTimer) + " | Score: " + to_string(score));
                window.draw(timeText);
            }

            // Game over sequence
            if(!Game) {
                sf::Clock gameover_clock;
                while(gameover_clock.getElapsedTime().asSeconds() < 3.0f){
                    Event e;
                    while(window.pollEvent(e)){
                        if(e.type == Event::Closed)
                            window.close();
                    }

                    window.clear();
                    if(single_Won) window.draw(si1);
                    else window.draw(sGameover);
                    window.display();
                }
                

                cout<<"\033[1;35m\nAlright, let's break it down. Here's what we got on Player 1:\033[0m"<<endl;
                cout<<"\033[1;35mTotal up movements      : "<<i<<"\033[0m"<<endl;
                cout<<"\033[1;35mTotal right movements   : "<<j<<"\033[0m"<<endl;
                cout<<"\033[1;35mTotal down movements    : "<<k<<"\033[0m"<<endl;
                cout<<"\033[1;35mTotal left movements    : "<<l<<"\033[0m"<<endl;
                cout<<"\033[1;35mConquered tiles         : "<<conqueredCount<<"\033[0m"<<endl;
                cout<<"\033[1;35mPlayer Score            : "<<score<<"\033[0m"<<endl;

                updatehighcores(score);
                temp = endMenu(window);
                Game = temp;

                if(Game){
                    if(!startMenu(window))
                    {
                        return 0;
                    }
                    backgroundmusic.stop();
                    backgroundmusic.play();

                    // Reset everything
                    x = N/2; y = 0; dx = 0; dy = 0;
                    i = 0; j = 0; k = 0; l = 0;
                    for(int i = 0; i < M; i++){
                        for(int j = 0; j < N; j++){
                            if(i == 0 || j == 0 || i == M-1 || j == N-1)
                                grid[i][j] = 1;
                            else
                                grid[i][j] = 0;
                        }
                    }
                  
                    for(int i = 0; i < 100; i++){
                        a[i].x = 300;
                        a[i].y = 300;
                        a[i].dx = 4 - rand()%8;
                        a[i].dy = 4 - rand()%8;
                        a[i].isAlive = true;
                        a[i].patterns_state = false;
                    }
                    
                    conqueredCount = 0;
                    score = 0;
                    difficulty = 1;
                    multiplayer = 0;
                    single_Won=0;
                    timer = 0;
                    powerUp = 0; powerUp1=0; powerUp2=0;
                    n = 0; n1=0; n2=0;
                    freeze = false;      
                    coldPhase = 0;
                    for(int i=0; i<5; i++) powerup[i]=0;
                    alreadyGiven = false;
                    for(int i=0; i<100; i++) a[i].isAlive=true;
                    treshold=1; bonus_count=0; reward_crit=10;

                    gameClock.restart();
                    gameTimer = 0;
                    patternActive = false;
                    enemy_velocity = 1.0;
                    if(fice.getStatus() == sf::Music::Playing) {
                      fice.stop();
                    }
                }
            }

            window.display();
        }    
    }

    else if(multiplayer == 1) {
        cout << "\033[1;35mPurple is player 2 on the right!\033[0m" << endl << endl;
        cout << "\033[1;33mOrange is player 1 on the left!\033[0m" << endl << endl;
        bool p1alive = 1, p2alive = 1;
        int xp1 = N-10, xp2 = 10, yp1 = 0, yp2 = 0;
        int dxp1 = 0, dxp2 = 0, dyp1 = 0, dyp2 = 0;
        int px1 = 0, py1 = 0, px2 = 0, py2 = 0;
        int a1 = 0, b1 = 0, c1 = 0, d1 = 0;
        int a2 = 0, b2 = 0, c2 = 0, d2 = 0;
        int conqueredCount1 = 0, conqueredCount2 = 0;
        int score1 = 0, score2 = 0;
        int prev_count1 = 0, prev_count2 = 0;
        int powerup1[5]={0}, powerup2[5]={0};
        float timer_p1 = 0, timer_p2 = 0;
        float delay_p1 = 0.07, delay_p2 = 0.07;


        while(window.isOpen())
        {
            p1_Won=0;
            p2_Won=0;
            multi_Won=0;
            float time = clock.getElapsedTime().asSeconds();
            clock.restart();
            
            timer_p1 += time;
            timer_p2 += time;
            enemy_velocity += 0.001;

            gameTimer = gameClock.getElapsedTime().asSeconds();
            trap_check_timer += time;

            if (!patternActive && gameTimer >= 30.0f)
            {
                patternActive = true;

                int patternedEnemies = enemyCount / 3;
                if (patternedEnemies < 1) patternedEnemies = 1;

                for (int i = 0; i < patternedEnemies; i++)
                {
                    a[i].switchToPattern();
                }
                
                cout<<"\033[1;36mYo, check it out! Some enemies are getting smarter with their patterns now!\033[0m"<<endl;
            }

            if (trap_check_timer > trap_check_delay) {
                trap_check_timer = 0;
                
                for (int i = 0; i < enemyCount; i++) {
                    if (a[i].isAlive && enemyTrapped(a[i].x, a[i].y)) {

                        a[i].isAlive = false;
                        cout<<"\033[1;32m\nGot one! Trapped an enemy in a tight space. That's chemistry, yo!\033[0m"<<endl;
                        cout<<"\033[1;32m[DEAD] Enemy has fallen.\033[0m"<<endl;
                        cout<<"\033[1;32m[ALERT] A turf war has begun between Player 1 and Player 2...\033[0m"<<endl;;

                        score1 += 25;
                        score2 += 25;
                    }
                }
            }
            
            static time_t enemyincrement = std::time(0);
            if(difficulty == 4 && std::difftime(std::time(0), enemyincrement) >= 20 && enemyCount <= 10){
                enemyCount += 2;
                cout<<"\n\033[1;31mThe enemies just keep stackin' up, man! It's like they're multiplying: "<<enemyCount<<"\033[0m"<<endl<<endl;
                enemyincrement = std::time(0);
            }
            
            // Event handling
            Event e;
            while(window.pollEvent(e))
            {
                if(e.type == Event::Closed) window.close();
                if(e.type == Event::KeyPressed)
                    if(e.key.code == Keyboard::Escape){
                        for(int i = 1; i < M-1; i++)
                            for (int j = 1; j < N-1; j++)
                                grid[i][j] = 0;
                        xp1 = 10;
                        xp2 = N-10;
                        yp1 = 0;
                        yp2 = 0;
                        p1alive = 1;
                        p2alive = 1;
                        Game = true;
                        
                        // Reset game timer and patterns and enemies
                        gameClock.restart();
                        gameTimer = 0;
                        patternActive = false;
                        
                        for (int i = 0; i < enemyCount; i++)
                        {
                            a[i].patterns_state = false;
                            a[i].isAlive = true;
                        }
                    }
            }
          // POWER-UP THINGY FOR PLAYER 1   
          int const pre_score1=score1;
          bool alreadyGiven1 = false;

          for(int i=0; i<n1; i++) {
            if(abs(score1 - powerup1[i]) <= 3) {
              alreadyGiven1 = true;
              break;
            }
          }

          if(!alreadyGiven1 && n1 < 5 && (abs(score1 - 50) <= 3 || abs(score1 - (70 + 30 * n1)) <= 3)) {
            powerup1[n1] = score1;
            powerUp1 += 1;
            cout << "\n\033[1;31mPlayer 1 acquired a time freezing powerup :D , you have \033[0m" << powerUp1 << "\033[1;31m Power Ups. \033[0m\n";
            n1 += 1;
          }

          if(powerUp1>0){             
            if (Keyboard::isKeyPressed(Keyboard::Space) && powerUp1 > 0 && std::difftime(std::time(0), enemyincrement) >= 3 && freeze == 0) {
              for(int i = 0; i < 100; i++)
                {a[i].oldDx = a[i].dx;
                a[i].oldDy = a[i].dy;}
      
                activatePowerup(powerUp1);       // Freeze enemies
                freeze = true;
                fice.play();
                coldPhase = std::time(0);      // Start freeze timer
                enemyincrement = coldPhase;}   // Update cooldown 
                if (freeze == 1 && std::difftime(std::time(0), coldPhase) >= 3) {
                  unfreeze(powerUp1);
                  freeze = false;}}

          // POWER-UP THINGY FOR PLAYER 2   
          int const pre_score2=score2;
          bool alreadyGiven2 = false;

          for(int i=0; i<n2; i++) {
            if(abs(score2 - powerup2[i]) <= 3) {
              alreadyGiven2 = true;
              break;
            }
          }
  
          if(!alreadyGiven2 && n2 < 5 && (abs(score2 - 50) <= 3 || abs(score2 - (70 + 30 * n2)) <= 3)) {
            powerup2[n2] = score2;
            powerUp2 += 1;
            cout << "\n\033[1;31mPlayer 2 acquired a time freezing powerup :D , you have \033[0m" << powerUp2 << "\033[1;31m Power Ups. \033[0m\n";
            n2 += 1;
          }

        if(powerUp2>0){             
          if (Keyboard::isKeyPressed(Keyboard::Space) && powerUp2 > 0 && std::difftime(std::time(0), enemyincrement) >= 3 && freeze == 0) {
            for(int i = 0; i < 100; i++)
              {a[i].oldDx = a[i].dx;
              a[i].oldDy = a[i].dy;}
      
              activatePowerup(powerUp2);       // Freeze enemies
              freeze = true;
              coldPhase = std::time(0);      // Start freeze timer
              enemyincrement = coldPhase;}   // Update cooldown 
      
              if (freeze == 1 && std::difftime(std::time(0), coldPhase) >= 3) {
              unfreeze(powerUp2);
              freeze = false;}}
            // Player 1 controls - Arrow keys
            if(p1alive) {
                if(Keyboard::isKeyPressed(Keyboard::Left)) {
                    dxp1 = -1; dyp1 = 0;
                }
                if(Keyboard::isKeyPressed(Keyboard::Right)) {
                    dxp1 = 1; dyp1 = 0;
                }
                if(Keyboard::isKeyPressed(Keyboard::Up)) {
                    dxp1 = 0; dyp1 = -1;
                }
                if(Keyboard::isKeyPressed(Keyboard::Down)) {
                    dxp1 = 0; dyp1 = 1;
                }
            }
            
            // Player 2 controls - WASD
            if(p2alive) {
                if(Keyboard::isKeyPressed(Keyboard::A)) {
                    dxp2 = -1; dyp2 = 0;
                }
                if(Keyboard::isKeyPressed(Keyboard::D)) {
                    dxp2 = 1; dyp2 = 0;
                }
                if(Keyboard::isKeyPressed(Keyboard::W)) {
                    dxp2 = 0; dyp2 = -1;
                }
                if(Keyboard::isKeyPressed(Keyboard::S)) {
                    dxp2 = 0; dyp2 = 1;
                }
            }

            if (!Game) continue;

            // Player 1 movement
            if (timer_p1 > delay_p1 && p1alive)
            {
                bool fromOwnTerritory = (grid[py1][px1] == 1)||(grid[py1][px1] == 4)||(grid[py1][px1] == 5);
                
                int prev_x = xp1;
                int prev_y = yp1;

                px1 = xp1;
                py1 = yp1;

                xp1 += dxp1;
                yp1 += dyp1;

                if (xp1 < 0) xp1 = 0;
                if (xp1 > N - 1) xp1 = N - 1;
                if (yp1 < 0) yp1 = 0;
                if (yp1 > M - 1) yp1 = M - 1;

                if (prev_x != xp1 || prev_y != yp1) {

                    if (prev_x > xp1) d1 += 1;      // Left movement
                    else if (prev_x < xp1) b1 += 1; // Right movement
                    if (prev_y > yp1) a1 += 1;      // Up movement
                    else if (prev_y < yp1) c1 += 1; // Down movement
                }
                
                // check collisions BEFORE marking new trail
                // check if player 1 hit their own trail
                // player should only die if they hit their trail when coming from unclaimed territory or their own trail
                if (grid[yp1][xp1] == 2 && !fromOwnTerritory) {
                    p1alive = 0;
                }

                if (grid[yp1][xp1] == 3) {
                    p1alive = false;
                }

                if(!p1alive) {
                    for(int i = 0; i < M; i++) {
                        for(int j = 0; j < N; j++) {
                            if(grid[i][j] == 2) grid[i][j] = 0;
                        }
                    }
                }
                else {

                    if (grid[yp1][xp1] == 0) grid[yp1][xp1] = 2;
                    handlePlayerTrail(xp1, yp1, dxp1, dyp1, 2, conqueredCount1, prev_count1, score1, sound);
                }
                
                bool onOwnTerritory = (grid[yp1][xp1] == 1)||(grid[yp1][xp1] == 4)||(grid[yp1][xp1] == 5);
                if (onOwnTerritory) {
                    dxp1 = 0;
                    dyp1 = 0;
                }
                timer_p1 = 0;
            }
            
            // Player 2 movement
            if (timer_p2 > delay_p2 && p2alive)
            {
                bool fromOwnTerritory = (grid[py2][px2] == 1)||(grid[py2][px2] == 4)||(grid[py2][px2] == 5);
                
                int prev_x = xp2;
                int prev_y = yp2;

                px2 = xp2;
                py2 = yp2;

                xp2 += dxp2;
                yp2 += dyp2;

                if (xp2 < 0) xp2 = 0;
                if (xp2 > N - 1) xp2 = N - 1;
                if (yp2 < 0) yp2 = 0;
                if (yp2 > M - 1) yp2 = M - 1;
                
                if (prev_x != xp2 || prev_y != yp2) {

                    if (prev_x > xp2) d2 += 1;      // Left movement
                    else if (prev_x < xp2) b2 += 1; // Right movement
                    if (prev_y > yp2) a2 += 1;      // Up movement
                    else if (prev_y < yp2) c2 += 1; // Down movement
                }
                
                // check collisions BEFORE marking new trail
                // check if player 2 hit their own trail
                // player should only die if they hit their trail when coming from unclaimed territory or their own trail
                if (grid[yp2][xp2] == 3 && !fromOwnTerritory) {
                    p2alive = 0;
                }

                if (grid[yp2][xp2] == 2) {
                    p2alive = false;
                }
                
                if(!p2alive) {
                    for(int i = 0; i < M; i++) {
                        for(int j = 0; j < N; j++) {
                            if(grid[i][j] == 3) grid[i][j] = 0;
                        }
                    }
                }
                else {

                    if (grid[yp2][xp2] == 0) grid[yp2][xp2] = 3;
                    handlePlayerTrail(xp2, yp2, dxp2, dyp2, 3, conqueredCount2, prev_count2, score2, sound);
                }
                
                bool onOwnTerritory = (grid[yp2][xp2] == 1)||(grid[yp2][xp2] == 4)||(grid[yp2][xp2] == 5);
                if (onOwnTerritory) {
                    dxp2 = 0;
                    dyp2 = 0;
                }
                timer_p2 = 0;
            }

            if(gridfilled()){
                cout<<"\033[1;31m\n\nHehehe... You won, amigo!\nGrid's all filled up.\n\033[0m";
                Game = 0;
                multi_Won=1;
            }
            
            // Check for player collision
            if (xp1 == xp2 && yp1 == yp2 && p1alive && p2alive) {
                p1alive = 0;
                p2alive = 0;
                cout<<"\033[1;31mCollision happened! They smashed into each other like CRAZY!\033[0m"<<endl;
                
                // mutually assured destruction
                for(int i = 0; i < M; i++) {
                    for(int j = 0; j < N; j++) {
                        if(grid[i][j] == 2 || grid[i][j] == 3) grid[i][j] = 0;
                    }
                }
            }
            
            if(p1alive == 0 && p2alive == 0) {
                Game = false;
            }

            for (int i = 0; i < enemyCount; i++) {
                if (a[i].isAlive) {
                    a[i].move();
                }
            }

        // Check if enemies hit player trails - danger comes from all sides - Walter
        for (int i = 0; i < enemyCount; i++) {
            int cellValue = grid[a[i].y / ts][a[i].x / ts];
            if (cellValue == 2) {
                p1alive = 0;
                // Clear player 1's trail - operation compromised! - Jesse
                for(int i = 0; i < M; i++) {
                    for(int j = 0; j < N; j++) {
                        if(grid[i][j] == 2) grid[i][j] = 0;
                    }
                }
            }
            if (cellValue == 3) {
                p2alive = 0;
                // Clear player 2's trail - second operation busted! - Jesse
                for(int i = 0; i < M; i++) {
                    for(int j = 0; j < N; j++) {
                        if(grid[i][j] == 3) grid[i][j] = 0;
                    }
                }
            }
            
            // Both players down - total business collapse - Walter
            if (p1alive == 0 && p2alive == 0) Game = false;
        }

            if(!freeze)window.clear(Color(25, 25, 50)); 
            else window.clear(Color(130, 222, 255));

        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
            {
                if (grid[i][j] == 0) continue;
                if (grid[i][j] == 1) sTile.setTextureRect(IntRect(0, 0, ts, ts));   // Walls
                if (grid[i][j] == 2) sTile.setTextureRect(IntRect(54, 0, ts, ts));  // Player 1's Trail
                if (grid[i][j] == 3) sTile.setTextureRect(IntRect(54, 0, ts, ts));  // Player 2;s Trail
                if (grid[i][j] == 4) sTile.setTextureRect(IntRect(18, 0, ts, ts));  // Player 2's Territory
                if (grid[i][j] == 5) sTile.setTextureRect(IntRect(108, 0, ts, ts)); //Player 1's Territory
                sTile.setPosition(j * ts, i * ts);
                window.draw(sTile);
            }
        //the Heisenberg of the game! - Jesse
        if(p1alive) {
            sTile.setTextureRect(IntRect(36, 0, ts, ts));
            sTile.setPosition(xp1 * ts, yp1 * ts);
            window.draw(sTile);
        }
        
        //the Jesse Pinkman to your Walter White - Walter
        if(p2alive) {
            sTile.setTextureRect(IntRect(72, 0, ts, ts));
            sTile.setPosition(xp2 * ts, yp2 * ts);
            window.draw(sTile);
        }

            for (int i = 0; i < enemyCount; i++)
            {
                if (a[i].isAlive) {
                    if (a[i].patterns_state) {
                        sEnemy.rotate(0);
                    } else {
                        sEnemy.rotate(5);
                    }
                    sEnemy.setPosition(a[i].x, a[i].y);
                    window.draw(sEnemy);
                }
            }
            

            if (fontLoaded) {
                timeText.setString("Time: " + formatTime(gameTimer) + " | Score Orange : " + to_string(score1) + " | Score Purple : " + to_string(score2));
                window.draw(timeText);
            }
            if(!Game) {
            sf::Clock gameover_clock;
            
            // the final reckoning - Walter
            cout << "\033[90m\nAlright. Here's how it went down.\033[0m" << endl;
            cout << "\033[90mPlayer 1 conquered tiles: " << conqueredCount1 << "\033[0m" << endl;
            cout << "\033[90mPlayer 2 conquered tiles: " << conqueredCount2 << "\033[0m" << endl;
            cout << "\033[90mPlayer 1 Score: " << score1 << "\033[0m" << endl;
            cout << "\033[90mPlayer 2 Score: " << score2 << "\033[0m" << endl;
            if (score1 > score2){
                cout << "\033[90mPlayer 1 wins. That’s it.\n\033[0m" << endl;
                p1_Won=1;}
            else if (score2 > score1){
                cout << "\033[90mPlayer 2 wins. No arguing it.\n\033[0m" << endl;
                p2_Won=1;}
            else{
                cout << "\033[90mIt’s a tie. Not bad.\033[0m\n" << endl;
                multi_Won=1;}


            while(gameover_clock.getElapsedTime().asSeconds() < 3.0f) {
                Event e;
                while(window.pollEvent(e)) {
                    if(e.type == Event::Closed)
                        window.close();
                }

                window.clear();
                if(p1_Won) window.draw(si2);
                else if(p2_Won) window.draw(si3);
                else if(multi_Won) window.draw(si4);
                else window.draw(sGameover);
                window.display();
            }

            cout<<"\033[33m\nLet’s break down the official move log for Player 1 — strictly for the record.\033[0m"<<endl;
            cout<<"\033[33mTotal up movements       : "<<a1<<"\033[0m"<<endl;
            cout<<"\033[33mTotal right movements    : "<<b1<<"\033[0m"<<endl;
            cout<<"\033[33mTotal down movements     : "<<c1<<"\033[0m"<<endl;
            cout<<"\033[33mTotal left movements     : "<<d1<<"\033[0m"<<endl;

            cout<<"\033[33mAnd now, Player 2’s tactical movements:\033[0m"<<endl;
            cout<<"\033[33mTotal up movements       : "<<a2<<"\033[0m"<<endl;
            cout<<"\033[33mTotal right movements    : "<<b2<<"\033[0m"<<endl;
            cout<<"\033[33mTotal down movements     : "<<c2<<"\033[0m"<<endl;
            cout<<"\033[33mTotal left movements     : "<<d2<<"\033[0m\n"<<endl;

            updatehighcores(max(score1, score2));
            // Show end menu - decide the fate of our operation - Walter
            temp = endMenu(window);
            Game = temp;
            p1_Won=0;
            p2_Won=0;
            multi_Won=0;

            if(Game) {

                // Restart everything - new game, new empire! - Jesse
                if(!startMenu(window)) {
                    return 0;
                }
                backgroundmusic.stop();
                backgroundmusic.play();
                xp1 = N-10; yp1 = 0; dxp1 = 0; dyp1 = 0;
                xp2 = 10; yp2 = 0; dxp2 = 0; dyp2 = 0;    
                p1alive = 1;
                p2alive = 1;
                a1 = 0; b1 = 0; c1 = 0; d1 = 0;

                for(int i = 0; i < M; i++) {
                    for(int j = 0; j < N; j++) {
                        if(i == 0 || j == 0 || i == M-1 || j == N-1)
                            grid[i][j] = 1;
                        else
                            grid[i][j] = 0;
                    }
                }
                for(int i = 0; i < 100; i++) {
                    a[i].x = 300;
                    a[i].y = 300;
                    a[i].dx = 4 - rand() % 8;
                    a[i].dy = 4 - rand() % 8;
                }
                for(int i=0; i<100; i++) a[i].isAlive=true;
                conqueredCount1 = 0;
                enemy_velocity = 1; 
                conqueredCount2 = 0;
                score1 = 0;
                score2 = 0;
                powerUp = 0; powerUp1=0; powerUp2=0;
                alreadyGiven1=0; alreadyGiven2=0;
                treshold=1; bonus_count=0; reward_crit=10;
                for(int i=0; i<5; i++){ powerup1[i]=0; powerup2[i]=0;}
                n = 0; n1=0; n2=0;
                alreadyGiven=false;
                freeze = false;      
                coldPhase = 0;
                difficulty=1;
                multiplayer=0;
                gameClock.restart();
                gameTimer = 0;
                patternActive = false;
                enemy_velocity = 1.0;
                if(fice.getStatus() == sf::Music::Playing) {
                   fice.stop();  
                }
                if(fice.getStatus() == sf::Music::Playing) {
                   fice.stop();  
                }

            }
        }

        window.display();
    }
}

return 0;
}
