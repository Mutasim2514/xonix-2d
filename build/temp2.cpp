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

    srand(time(0));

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

    bool exitGame = false;
    
    // Main game loop - continue until user quits the application
    while (window.isOpen() && !exitGame) {
        // Setting the boundaries
        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
                if (i == 0 || j == 0 || i == M - 1 || j == N - 1)
                    grid[i][j] = 1;
        
        // Clear the grid for new game
        for(int i = 1; i < M-1; i++)
            for (int j = 1; j < N-1; j++)
                grid[i][j] = 0;
        
        bool Game = true;
        int temp = 0;
        bool single_Won=0, multi_Won=0, p1_Won=0, p2_Won=0;
        
        // Display start menu and get game mode
        if(!startMenu(window)) {
            exitGame = true;
            continue; // Skip to next iteration which will exit
        }
        
        if(difficulty<4) enemyCount*=2;
        cout<<"\033[32m\nYo, Mr. White! We're throwin' out the difficulty level, check it: "<<difficulty<<"\033[0m"<<endl<<endl;
        cout<<"\033[1;33mThe enemy count's climbing. We're at: "<<enemyCount<<". Keep your eyes on the bigger picture.\033[0m"<<endl<<endl;
        
        // Timers and game variables
        float timer = 0, delay = 0.07;
        float enemy_velocity = 1.0;
        float gameTimer = 0;
        bool patternActive = false;
        float trap_check_timer = 0;
        float trap_check_delay = 0.5;
        
        Clock clock;
        Clock gameClock;
        
        // Single player mode
        if(multiplayer == 0) {
            int x = N/2, y = 0, dx = 0, dy = 0;
            int treshold = 1, bonus_count = 0, reward_crit = 10;
            int score = 0;
            int conqueredCount = 0;
            int prev_conquered = 0;
            int i = 0, j = 0, k = 0, l = 0;
            int powerup[5]={0};
            
            // Single player game loop
            while(Game && window.isOpen() && !exitGame) {
                single_Won=0;
                float time = clock.getElapsedTime().asSeconds();
                clock.restart();
                timer += time;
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
                
                // Check if enemies are trapped in small areas
                if (trap_check_timer > trap_check_delay) {
                    trap_check_timer = 0;
                    
                    for (int i = 0; i < enemyCount; i++) {
                        if (a[i].isAlive && enemyTrapped(a[i].x, a[i].y)) {
                            a[i].isAlive = false;
                            cout<<"\033[1;32mGot one! Trapped an enemy in a tight space. That's chemistry, yo!\033[0m"<<endl;
                            score += 50;
                        }
                    }
                }
                
                static time_t enemyincrement = std::time(0);
                if(difficulty == 4 && std::difftime(std::time(0), enemyincrement) >= 20){
                    if (enemyCount <= 10) enemyCount += 2;
                    cout<<"\n\033[1;31mYo, Mr. White! The enemies just keep stackin' up, man! It's like they're multiplying: "<<enemyCount<<"\033[0m"<<endl<<endl;
                    enemyincrement = std::time(0);
                }
                
                // Event handling
                Event e;
                while(window.pollEvent(e))
                {
                    if(e.type == Event::Closed) {
                        window.close();
                        exitGame = true;
                    }
                    if(e.type == Event::KeyPressed)
                        if(e.key.code == Keyboard::Escape){
                            Game = false; // End current game and return to menu
                        }
                }
                
                // POWER-UP THINGY FOR SINGLE PLAYER  
                int const pre_score=score;
                bool alreadyGiven = false;
                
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
                        for(int i = 0; i < 11; i++) {
                            a[i].oldDx = a[i].dx;
                            a[i].oldDy = a[i].dy;
                        }
                        
                        activatePowerup(powerUp);        // Freeze enemies
                        freeze = true;
                        freezeStart = std::time(0);      // Start freeze timer
                        enemyincrement = freezeStart;    // Update cooldown 
                    }
                    
                    if (freeze == 1 && std::difftime(std::time(0), freezeStart) >= 3) {
                        unfreeze(powerUp);
                        freeze = false;
                    }
                }
                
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
                
                // Move the player according to delay timing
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
                    cout<<"\033[1;31m\n\nHehehe... You won, amigo!\nGrid's all filled up — that's *muy* impressive!\033[0m";
                    single_Won=1;
                    Game = false;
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
                window.clear(Color(25, 25, 50)); 
                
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
                            sEnemy.rotate(8);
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
                

                cout<<"\033[1;35m\nAlright, let's break it down, hotshot. Here's what we got on Player 1:\033[0m"<<endl;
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
                  
                    for(int i = 0; i < 10; i++){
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
                    

                    gameClock.restart();
                    gameTimer = 0;
                    patternActive = false;
                    enemy_velocity = 1.0;
                }
            }
                
                window.display();
            }
        }
        // Multiplayer mode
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
            
            // Multiplayer game loop
            while(Game && window.isOpen() && !exitGame)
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
                    cout<<"\n\033[1;31mYo, Mr. White! The enemies just keep stackin' up, man! It's like they're multiplying: "<<enemyCount<<"\033[0m"<<endl<<endl;
                    enemyincrement = std::time(0);
                }
                
                // Event handling
                Event e;
                while(window.pollEvent(e))
                {
                    if(e.type == Event::Closed) {
                        window.close();
                        exitGame = true;
                    }
                    if(e.type == Event::KeyPressed)
                        if(e.key.code == Keyboard::Escape){
                            Game = false; // End current game and return to menu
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
                        for(int i = 0; i < 11; i++) {
                            a[i].oldDx = a[i].dx;
                            a[i].oldDy = a[i].dy;
                        }
                        
                        activatePowerup(powerUp1);       // Freeze enemies
                        freeze = true;
                        freezeStart = std::time(0);      // Start freeze timer
                        enemyincrement = freezeStart;    // Update cooldown 
                    }
                    
                    if (freeze == 1 && std::difftime(std::time(0), freezeStart) >= 3) {
                        unfreeze(powerUp1);
                        freeze = false;
                    }
                }
                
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
                        for(int i = 0; i < 11; i++) {
                            a[i].oldDx = a[i].dx;
                            a[i].oldDy = a[i].dy;
                        }
                        
                        activatePowerup(powerUp2);       // Freeze enemies
                        freeze = true;
                        freezeStart = std::time(0);      // Start freeze timer
                        enemyincrement = freezeStart;    // Update cooldown 
                    }
                    
                    if (freeze == 1 && std::difftime(std::time(0), freezeStart) >= 3) {
                        unfreeze(powerUp2);
                        freeze = false;
                    }
                }
                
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
                    cout<<"\033[1;31m\n\nHehehe... You won, amigo!\nGrid's all filled up — that's *muy* impressive!\n\033[0m";
                    Game = false;
                    multi_Won=1;
                }
                
                // Check for player collision
                if (xp1 == xp2 && yp1 == yp2 && p1alive && p2alive) {
                    p1alive = 0;
                    p2alive = 0;
                    cout<<"\033[1;31mTIGHT, TIGHT, TIGHT! They smashed into each other like CRAZY!\033[0m"<<endl;
                    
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
                
                window.clear(Color(25, 25, 50)); 
                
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
                            sEnemy.rotate(8);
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
                
                //game ending things for multi
                            if(!Game) {
            sf::Clock gameover_clock;
            
            // the final reckoning - Walter
            cout << "\033[90m\nAlright. Here's how it went down.\033[0m" << endl;
            cout << "\033[90mPlayer 1 conquered tiles: " << conqueredCount1 << "\033[0m" << endl;
            cout << "\033[90mPlayer 2 conquered tiles: " << conqueredCount2 << "\033[0m" << endl;
            score1 = (conqueredCount1/10) * enemyCount;
            score2 = (conqueredCount2/10) * enemyCount;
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


            cout<<"\033[33m]\nYo, Walter, let’s break down the official move log for Player 1 — strictly for the record.\033[0m"<<endl;
            cout<<"\033[33mTotal up movements       : "<<a1<<"\033[0m"<<endl;
            cout<<"\033[33mTotal right movements    : "<<b1<<"\033[0m"<<endl;
            cout<<"\033[33mTotal down movements     : "<<c1<<"\033[0m"<<endl;
            cout<<"\033[33mTotal left movements     : "<<d1<<"\033[0m"<<endl;

            cout<<"\033[33mAnd now, counselor’s notes on Player 2’s legal... I mean tactical movements:\033[0m"<<endl;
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
                xp1 = 10; yp1 = 0; dxp1 = 0; dyp1 = 0;
                xp2 = N-10; yp2 = 0; dxp2 = 0; dyp2 = 0;    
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
                for(int i = 0; i < 10; i++) {
                    a[i].x = 300;
                    a[i].y = 300;
                    a[i].dx = 4 - rand() % 8;
                    a[i].dy = 4 - rand() % 8;
                }
                conqueredCount1 = 0;
                enemy_velocity = 1; 
                conqueredCount2 = 0;
                score1 = 0;
                score2 = 0;
                difficulty=1;
                multiplayer=0;

            }
        }
                
                window.display();
            }
        }
        
        // Reset enemies for next game
        for (int i = 0; i < enemyCount; i++) {
            a[i].patterns_state = false;
            a[i].isAlive = true;
        }
    }
    
    return 0;
}
