const R: usize = 40;
const C: usize = 40;

fn print_grid(grid: [[u8; C]; R]) {
    for row in 0..R {
        for col in 0..C {
            if grid[row][col] == 1 {
                print!("@");
            } else {
                print!(".");
            }
        }
        println!();
    }
}

fn count_neighbors(grid: [[u8; C]; R], row: usize, col: usize) -> u8 {
    let mut count = 0;

    for dx in -1isize..=1 {
        for dy in -1isize..=1 {
            if dx == 0 && dy == 0 {
                continue;
            }

            let nr = row as isize + dx;
            let nc = col as isize + dy;

            if nr < 0 || nr >= R as isize || nc < 0 || nc >= C as isize {
                continue;
            }

            if grid[nr as usize][nc as usize] == 1 {
                count += 1;
            }
        }
    }

    count
}

fn next_generation(grid: &mut [[u8; C]; R]) {
    let temp = grid.clone();

    for x in 0..R {
        for y in 0..C {
            let is_alive = temp[x][y] == 1;
            let neighbors = count_neighbors(temp, x, y);

            if is_alive && (neighbors == 2 || neighbors == 3) {
                grid[x][y] = 1;
            } else if !is_alive && neighbors == 3 {
                grid[x][y] = 1;
            } else {
                grid[x][y] = 0;
            }
        }
    }
}

fn load_standard(path: &str, grid: &mut [[u8; C]; R]) {
    let file = std::fs::read_to_string(path).expect("Failed to open file");

    for (x, line) in file.lines().enumerate() {
        if x >= R {
            break;
        }

        for (y, char) in line.chars().enumerate() {
            if y >= C {
                break;
            }

            if char == '@' {
                grid[x][y] = 1;
            } else {
                grid[x][y] = 0;
            }
        }
    }
}

fn main() {
    let mut grid = [[0u8; C]; R];

    load_standard("gun.txt", &mut grid);

    loop {
        std::thread::sleep(std::time::Duration::from_millis(200));
        print!("{esc}[2J{esc}[1;1H", esc = 27 as char);
        print_grid(grid);
        next_generation(&mut grid);
    }
}
