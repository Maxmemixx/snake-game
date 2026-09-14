#include "GameController.h"

void GameController::initialize()
{
    paused = false;
    score = 0;
    windowWidth = 1250;
    windowHeight = 1250;
    gameState = GameState::MENU;

    std::ifstream highscoreFileRead("assets/highscore.txt"); //Opens file for reading

    try
    {
        if (!highscoreFileRead.is_open())
        {
            throw std::runtime_error("Failed to open highscore.txt");
        }

        highscoreFileRead >> highscore; //Reads whats in highscore.txt and stores it in the variable highscore

    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    highscoreFileRead.close();

    window.create(sf::VideoMode(windowWidth, windowHeight), "Snake", sf::Style::Titlebar | sf::Style::Close);

    //Limits the frame rate and is used to determine the speed of the game
    window.setFramerateLimit(10);

    snake = std::make_unique<Snake>();
    food = std::make_unique<Food>();

    //Adding snake and food to the gameObjects vector
    gameObjects.push_back(snake.get());
    gameObjects.push_back(food.get());

    playButton = std::make_unique<Button>("Play", sf::Vector2f(500, 350));
    quitButton = std::make_unique<Button>("Quit", sf::Vector2f(500, 550));
    playAgainButton = std::make_unique<Button>("Play again", sf::Vector2f(390, 400));

    if (!font.loadFromFile("assets/Anta-Regular.ttf"))
    {
        std::cout << "Failed to load font: Anta-Regular.ttf." << std::endl;
    }
    pauseText.setFont(font);
    pauseText.setString("Paused");
    pauseText.setCharacterSize(100);
    pauseText.setFillColor(sf::Color::White);
    pauseText.setPosition(400, 300);

    titleText.setFont(font);
    titleText.setString("Snake");
    titleText.setCharacterSize(140);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(400, 100);

    gameOverText.setFont(font);
    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(140);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(230, 100);

    scoreText.setFont(font);
    scoreText.setString("Score: " + std::to_string(score));
    scoreText.setCharacterSize(50);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(500, 270);

    highscoreText.setFont(font);
    highscoreText.setString("Highscore: " + std::to_string(highscore));
    highscoreText.setCharacterSize(50);
    highscoreText.setFillColor(sf::Color::White);
    highscoreText.setPosition(450, 340);
}

GameController::GameController()
{
    initialize();
}

GameController::~GameController()
{
    
}

bool GameController::running() const
{
    return window.isOpen();
}

void GameController::run()
{
    while (running())
    {
        processEvents();

        if (!running())
            break;

        if (!paused)
        {
            update();
        }

        render();
    }
}

void GameController::processEvents()
{

    sf::Event event;
    while (window.pollEvent(event)) 
    {
        if (event.type == sf::Event::Closed) 
        {
            window.close();
        }
        //Handles all the key presses to change direction, pause or close the game
        if (event.type == sf::Event::KeyPressed) 
        {
            switch (event.key.code)
            {
            case sf::Keyboard::W:
                if (snake->getDirection() != Direction::DOWN && gameState == GameState::PLAYING && !paused)
                {
                    snake->setDirection(Direction::UP);
                }
                break;
            case sf::Keyboard::S:
                if (snake->getDirection() != Direction::UP && gameState == GameState::PLAYING && !paused)
                {
                    snake->setDirection(Direction::DOWN);
                }
                break;
            case sf::Keyboard::A:
                if (snake->getDirection() != Direction::RIGHT && gameState == GameState::PLAYING && !paused)
                {
                    snake->setDirection(Direction::LEFT);
                }
                break;
            case sf::Keyboard::D:
                if (snake->getDirection() != Direction::LEFT && gameState == GameState::PLAYING && !paused)
                {
                    snake->setDirection(Direction::RIGHT);
                }
                break;
            case sf::Keyboard::Escape:
                window.close();
                break;
            case sf::Keyboard::P:
                if (gameState == GameState::PLAYING)
                {
                    pause();
                }
                break;
            }
        }
        if (gameState == GameState::MENU)
        {
            //Handles all of the mouse button presses for clicking on buttons while in MENU state
            if (event.type == sf::Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
                    if (playButton->isClicked(mousePosition))
                    {
                        gameState = GameState::PLAYING;
                    }
                    if (quitButton->isClicked(mousePosition))
                    {
                        window.close();
                    }
                }
            }
        }
        if (gameState == GameState::GAME_OVER)
        {
            //Handles all of the mouse button presses for clicking on buttons while in GAME_OVER state
            if (event.type == sf::Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
                    if (playAgainButton->isClicked(mousePosition))
                    {
                        score = 0;
                        window.setTitle("Score: " + std::to_string(score));
                        snake->reset();
                        gameState = GameState::PLAYING;
                    }
                    if (quitButton->isClicked(mousePosition))
                    {
                        window.close();
                    }
                }
            }
        }
    }
}

void GameController::update()
{
    if (gameState == GameState::PLAYING)
    {
        snake->update();
        checkCollision();
    }
}

void GameController::render()
{
    if (gameState == GameState::MENU)
    {
        window.clear();
        window.draw(titleText);
        playButton->draw(window);
        quitButton->draw(window);
        window.display();
    }
    if (gameState == GameState::PLAYING)
    {
        window.clear();

        //Loops through the gameObjects vector and draws snake and food.
        for (size_t i = 0; i < gameObjects.size(); ++i) 
        {
            gameObjects[i]->draw(window);
        }

        if (paused)
        {
            window.draw(pauseText);
        }

        window.display();
    }
    if (gameState == GameState::GAME_OVER)
    {
        window.clear();
        window.draw(gameOverText);
        window.draw(scoreText);
        window.draw(highscoreText);
        playAgainButton->draw(window);
        quitButton->draw(window);
        window.display();
    }
}

void GameController::pause()
{
    paused = !paused; //Changes false to true or true to false
}

void GameController::checkCollision()
{
    if (isSnakeCollidingWithFood(*snake, *food))
    {
        food->update(); //Updates position of the food object.
        snake->grow(); //Adds a new segment to the snake.
        updateScore(); //Increases score by 1
    }

    if (isSnakeOutsideWindow(*snake))
    {
        gameOver(); //Updates highscore if new highscore and sets gameState to PLAYING
    }
    
    if (snake->isSnakeCollidingWithItself())
    {
        gameOver(); //Updates highscore if new highscore and sets gameState to PLAYING
    }
}

bool GameController::isSnakeOutsideWindow(const Snake& snake) const
{
    sf::Vector2f headPosition = snake.getHeadPosition();

    //Checks if the head is outside the window bounds
    if (headPosition.x < 0 || headPosition.x >= windowWidth ||
        headPosition.y < 0 || headPosition.y >= windowHeight) 
    {
        return true;
    }

    return false;
}

bool GameController::isSnakeCollidingWithFood(const Snake& snake, const Food& food) const
{
    sf::Vector2f headPosition = snake.getHeadPosition();
    sf::Vector2f foodPosition = food.getPosition();

    if (headPosition == foodPosition)
    {
        return true;
    }

    return false;
}

void GameController::updateScore()
{
    score++;
    window.setTitle("Score: " + std::to_string(score));
}

void GameController::updateHighscore()
{
    std::ofstream highscoreFileWrite;

    try 
    {
        highscoreFileWrite.open("assets/highscore.txt"); //Opens the file for writing

        if (!highscoreFileWrite) //If the file could not be opened 
        {
            throw std::runtime_error("Failed to open highscore.txt for writing.");
        }

        highscoreFileWrite << score << std::endl; //Writes score to file
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    highscoreFileWrite.close();
}

bool GameController::newHighscore()
{
    std::ifstream highscoreFileRead("assets/highscore.txt"); //Opens the file for reading
    try 
    {
        if (!highscoreFileRead.is_open())
        {
            throw std::runtime_error("Failed to open highscore.txt");
        }

        //Stores whats in highscore.txt in the variable highscore
        highscoreFileRead >> highscore;

        if (score > highscore)
        {
            return true;
        }
    }
    catch (const std::exception& e) 
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    highscoreFileRead.close();
    return false;
}

void GameController::gameOver()
{
    scoreText.setString("Score: " + std::to_string(score)); //Sets the scoreText with new score value. 

    //If the new score is higher than your highscore
    if (newHighscore()) 
    {
        updateHighscore();

        //Reads the updated highscore
        std::ifstream highscoreFileRead("assets/highscore.txt"); //Opens the file
        try
        {
            if (!highscoreFileRead.is_open())
            {
                throw std::runtime_error("Failed to open highscore.txt");
            }

            highscoreFileRead >> highscore; //Stores whats in highscore.txt in the variable highscore

        }
        catch (const std::exception& e)
        {
            std::cerr << "Error: " << e.what() << std::endl;
        }

        highscoreFileRead.close();

        highscoreText.setString("Highscore: " + std::to_string(highscore)); //Sets highscoreText to the new highscore
    }

    gameState = GameState::GAME_OVER;
}
