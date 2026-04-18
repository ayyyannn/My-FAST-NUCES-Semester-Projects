#include <SFML/Graphics.hpp>  
#include <ctime>           
#include <memory>            
          
#include <cstdlib>            
#include <iostream>           

using namespace std;
using namespace sf;

// dimension and size constants
const int ROWS = 20;
const int COLS = 10;
const int TILE_SIZE = 30;
const int BLOCK_COUNT = 4; // each piece is made of 4 blocks

//  abstract base class, methods will be overriden

class Piece {
protected:
    Color color;                     // Color of the piece
                // Rotation state (not used deeply here)
    Vector2i blocks[BLOCK_COUNT];   

public:
    Piece(Color c) : color(c) {}
    virtual void rotate() = 0;          
    virtual void resetRotation() = 0;//default orientation of the tiles for each piece pure virty   
    const Vector2i* getBlocks() const { return blocks; } // getter for pointer to blocks
    Color getColor() const { return color; }          
    virtual ~Piece() {}               // Virtual destructor

   
    void move(int dx, int dy) {
        for (int i = 0; i < BLOCK_COUNT; ++i)
            blocks[i] += Vector2i(dx, dy);
    }
};

// derived pieces

class IPiece : public Piece {
public:
    IPiece() : Piece(Color::Cyan) { resetRotation(); }

    // pivot rotation
    void rotate() override {
        Vector2i pivot = blocks[1];
        for (int i = 0; i < BLOCK_COUNT; ++i) {
            int x = blocks[i].x - pivot.x;
            int y = blocks[i].y - pivot.y;
            blocks[i].x = pivot.x - y;
            blocks[i].y = pivot.y + x;
        }
    }

    // Set initial block positions
    void resetRotation() override {
        blocks[0] = Vector2i(3, 1);
        blocks[1] = Vector2i(4, 1);  // Pivot
        blocks[2] = Vector2i(5, 1);
        blocks[3] = Vector2i(6, 1);
    }
};

class OPiece : public Piece {
public:
    OPiece() : Piece(Color::Yellow) { resetRotation(); }

    void rotate() override {}  // No rotation needed 

    void resetRotation() override {
        blocks[0] = Vector2i(4, 0);
        blocks[1] = Vector2i(5, 0);
        blocks[2] = Vector2i(4, 1);
        blocks[3] = Vector2i(5, 1);
    }
};



class TPiece : public Piece {
public:
    TPiece() : Piece(Color::Magenta) { resetRotation(); }
    void rotate() override {
        Vector2i pivot = blocks[1];
        for (int i = 0; i < BLOCK_COUNT; ++i) {
            int x = blocks[i].x - pivot.x;
            int y = blocks[i].y - pivot.y;
            blocks[i].x = pivot.x - y;
            blocks[i].y = pivot.y + x;
        }
    }
    void resetRotation() override {
        blocks[0] = Vector2i(3, 0);
        blocks[1] = Vector2i(4, 0);
        blocks[2] = Vector2i(5, 0);
        blocks[3] = Vector2i(4, 1);
    }
};

class JPiece : public Piece {
public:
    JPiece() : Piece(Color(0, 0, 255)) { resetRotation(); }
    void rotate() override {
        Vector2i pivot = blocks[1];
        for (int i = 0; i < BLOCK_COUNT; ++i) {
            int x = blocks[i].x - pivot.x;
            int y = blocks[i].y - pivot.y;
            blocks[i].x = pivot.x - y;
            blocks[i].y = pivot.y + x;
        }
    }
    void resetRotation() override {
        blocks[0] = Vector2i(3, 0);
        blocks[1] = Vector2i(4, 0);
        blocks[2] = Vector2i(5, 0);
        blocks[3] = Vector2i(5, 1);
    }
};

class LPiece : public Piece {
public:
    LPiece() : Piece(Color(255, 165, 0)) { resetRotation(); }
    void rotate() override {
        Vector2i pivot = blocks[1];
        for (int i = 0; i < BLOCK_COUNT; ++i) {
            int x = blocks[i].x - pivot.x;
            int y = blocks[i].y - pivot.y;
            blocks[i].x = pivot.x - y;
            blocks[i].y = pivot.y + x;
        }
    }
    void resetRotation() override {
        blocks[0] = Vector2i(3, 0);
        blocks[1] = Vector2i(4, 0);
        blocks[2] = Vector2i(5, 0);
        blocks[3] = Vector2i(3, 1);
    }
};

class SPiece : public Piece {
public:
    SPiece() : Piece(Color::Green) { resetRotation(); }
    void rotate() override {
        Vector2i pivot = blocks[1];
        for (int i = 0; i < BLOCK_COUNT; ++i) {
            int x = blocks[i].x - pivot.x;
            int y = blocks[i].y - pivot.y;
            blocks[i].x = pivot.x - y;
            blocks[i].y = pivot.y + x;
        }
    }
    void resetRotation() override {
        blocks[0] = Vector2i(4, 0);
        blocks[1] = Vector2i(5, 0);
        blocks[2] = Vector2i(3, 1);
        blocks[3] = Vector2i(4, 1);
    }
};

class ZPiece : public Piece {
public:
    ZPiece() : Piece(Color::Red) { resetRotation(); }
    void rotate() override {
        Vector2i pivot = blocks[1];
        for (int i = 0; i < BLOCK_COUNT; ++i) {
            int x = blocks[i].x - pivot.x;
            int y = blocks[i].y - pivot.y;
            blocks[i].x = pivot.x - y;
            blocks[i].y = pivot.y + x;
        }
    }
    void resetRotation() override {
        blocks[0] = Vector2i(3, 0);
        blocks[1] = Vector2i(4, 0);
        blocks[2] = Vector2i(4, 1);
        blocks[3] = Vector2i(5, 1);
    }
};


class Board {
public:
    Board() {
        for (int y = 0; y < ROWS; ++y) {
            for (int x = 0; x < COLS; ++x) {
                grid[y][x] = false;
                colors[y][x] = Color::Black;//board constructor 
            }
        }
    }

    // validation of the positiong of piece
    bool isValid(const Vector2i* blocks) const {
        for (int i = 0; i < BLOCK_COUNT; ++i) {
            int x = blocks[i].x;
            int y = blocks[i].y;
            if (x < 0 || x >= COLS || y >= ROWS) return false;
            if (y >= 0 && grid[y][x]) return false;
        }
        return true;
    }

    //fix the piece
    void place(const Vector2i* blocks, Color color) {
        for (int i = 0; i < BLOCK_COUNT; ++i) {
            int x = blocks[i].x;
            int y = blocks[i].y;
            if (y >= 0) {
                if (grid[y][x]) {
                    cout << "=======GAME OVER=======" << endl;
                    exit(0);
                }
                grid[y][x] = true;
                colors[y][x] = color;
            }
        }
        clearLines(); // clear completed lines after placing if applicable
    }

    // draw the board tiles
    void draw(RenderWindow& win) const {
        RectangleShape tile(Vector2f(TILE_SIZE - 2, TILE_SIZE - 2));
        for (int y = 0; y < ROWS; ++y) {
            for (int x = 0; x < COLS; ++x) {
                if (grid[y][x]) {
                    tile.setFillColor(colors[y][x]);
                    tile.setPosition(x * TILE_SIZE, y * TILE_SIZE);
                    win.draw(tile);
                }
            }
        }
    }

private:
    void clearLines() {
        for (int y = ROWS - 1; y >= 0; --y) {
            bool full = true;
            for (int x = 0; x < COLS; ++x) {
                if (!grid[y][x]) {
                    full = false;
                    break;
                }
            }
            if (full) {
                // Move all lines above down
                for (int ty = y; ty > 0; --ty) {
                    for (int x = 0; x < COLS; ++x) {
                        grid[ty][x] = grid[ty - 1][x];
                        colors[ty][x] = colors[ty - 1][x];
                    }
                }
                // Clear top line
                for (int x = 0; x < COLS; ++x) {
                    grid[0][x] = false;
                    colors[0][x] = Color::Black;
                }
                ++y; 
            }
        }

    }

    bool grid[ROWS][COLS];     
    Color colors[ROWS][COLS];  
};


class Game {
public:
    Game() : window(VideoMode(COLS* TILE_SIZE, ROWS* TILE_SIZE), "Tetris") {
        spawnPiece();             // spawn the first piece
        dropClock.restart();      // start the drop timer
    }

    void run() {
        while (window.isOpen()) {
            processEvents();     //gameloop
            update();           
            render();          
        }
    }

private:
    //keyboard and window events
    void processEvents() {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();
            if (event.type == Event::KeyPressed) {
                switch (event.key.code) {
                case Keyboard::Left: move(-1); break;
                case Keyboard::Right: move(1); break;
                case Keyboard::Up:    // Rotate piece
                    activePiece->rotate();
                    if (!board.isValid(activePiece->getBlocks()))
                        for (int i = 0; i < 3; ++i) activePiece->rotate();
                    break;
                case Keyboard::Down: tick(); break; // Drop faster
                default: break;
                }
            }
        }
    }

    
    void update() {
        if (dropClock.getElapsedTime().asSeconds() > 0.5f) {
            tick();
            dropClock.restart();
        }
    }

    // Draw game state
    void render() {
        window.clear();
        board.draw(window);  // draw locked tiles

        // draw  the current active pice
        RectangleShape tile(Vector2f(TILE_SIZE - 2, TILE_SIZE - 2));
        tile.setFillColor(activePiece->getColor());
        for (int i = 0; i < BLOCK_COUNT; ++i) {
            Vector2i b = activePiece->getBlocks()[i];
            if (b.y >= 0) {
                tile.setPosition(b.x * TILE_SIZE, b.y * TILE_SIZE);
                window.draw(tile);
            }
        }
        window.display();
    }

    // move piece down by one
    void tick() {
        activePiece->move(0, 1);
        if (!board.isValid(activePiece->getBlocks())) {
            activePiece->move(0, -1);
            board.place(activePiece->getBlocks(), activePiece->getColor());
            spawnPiece();  // new piece after placement
        }
    }

    // move piece horizontally
    void move(int dx) {
        activePiece->move(dx, 0);
        if (!board.isValid(activePiece->getBlocks()))
            activePiece->move(-dx, 0);
    }

    //  new random piece
    void spawnPiece() {
        int type = rand() % 7;
        switch (type) {
        case 0: activePiece = make_unique<IPiece>(); break;
        case 1: activePiece = make_unique<OPiece>(); break;
        case 2: activePiece = make_unique<TPiece>(); break;
        case 3: activePiece = make_unique<JPiece>(); break;
        case 4: activePiece = make_unique<LPiece>(); break;
        case 5: activePiece = make_unique<SPiece>(); break;
        case 6: activePiece = make_unique<ZPiece>(); break;
        }
    }

    RenderWindow window;
    Board board;
    unique_ptr<Piece> activePiece;
    Clock dropClock;  // Controls falling speed
};


int main() {
    srand(static_cast<unsigned int>(time(nullptr))); 
    Game game;
    game.run(); // Start game loop
    return 0;
}
