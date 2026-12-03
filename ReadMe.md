
# RedChart - The grapical charting tool, all in one for your needs
- Written in C++ with Yahoo Finance's API implementation and simple graphing abilities.
- currently [WIP] @ [red0xx.top](https://red0xx.top/?r=redchartcpp)
<img width="1000" height="544" alt="image" src="https://github.com/user-attachments/assets/09584d9f-a761-48ae-b9e8-2a59bf95cf49" />

<details>

<summary><b>Older updates</b></summary>

#### 8/14/2025
> ### Added Gui + Readable Chart 

- Loads Config and handles chart data.

- Doesn't really work well with large sets of data, I will be fixing that soon.

- The candles coloring can be buggy and I'm also fixing that.

- Should be more updates to come

#### 7/28/2025
> ### Added Menu

- Prints Menu 

- Handles User input

> ### Modified Parsing Output

- Looks a little different + with line counter

#### 7/24/2025
> ### Added Config Handling 

- Reads .cfg file

- Loads values from cfg

- Likely gives a segmentation fault

> ### Added CSV Handling 

- Reads .csv file

- Loads values from csv and stores them into a Chart hashmap.

- Likely gives a segmentation fault

</details>

#### 5/3/2026-5.16 

> ### Major update: Added GUI fixes and Yahoo finance fetching is now available.
- Fetch ANY chart ticker supported by yahoo finance's api and load it onto the chart

- Chart readability bugs sqaushed!

> #### Config viewing revamp,
- can now edit config within the gui and pick charts to read with ease!
  
>### The RoadMap
>- Add indicator functionality
>- UI Revamp with nice panelling and red coloring
>- Graphing improvements, sizing changes and better visibility
>- Add Custom candle colors and different candle types
>- EMAs, SDs and other built in indicators
>- Webhook functionality

## Build with 
Needs g++ (C++17), make, pkg-config, SDL3, libcurl and OpenGL headers.

```zsh
# Fedora
sudo dnf install gcc-c++ make pkgconf SDL3-devel libcurl-devel mesa-libGL-devel
# Debian / Ubuntu (SDL3 needs 25.04+ or a source build)
sudo apt install g++ make pkg-config libsdl3-dev libcurl4-openssl-dev libgl-dev
```

```zsh
red0-x@red:~$ git clone https://github.com/red0-x/cppRedChart.git && cd cppRedChart/redchart/

red0-x@red:~$ make -j

red0-x@red:~$ ./build/redchart
```

Other targets: `make test` runs the CSV loader tests, `make cli` builds the text menu as `build/redchart-cli`, `make clean`.

CSV files are tab separated `Time Open High Low Close Volume` with UTC timestamps (`2025-04-15 04:56:00`). Header lines are skipped and bad rows are reported and skipped instead of crashing.
