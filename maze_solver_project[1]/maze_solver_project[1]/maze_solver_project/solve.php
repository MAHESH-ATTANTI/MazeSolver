<?php
if ($_SERVER["REQUEST_METHOD"] === "POST") {
    $json = json_decode(file_get_contents("php://input"), true);
    $maze = $json["maze"];
    $rows = count($maze);
    $cols = count($maze[0]);

    // Build input string
    $input = "$rows $cols\n";
    foreach ($maze as $row) {
        $input .= implode(" ", $row) . "\n";
    }

    // Run the C++ program
    $cmd = "maze_solver.exe"; // Make sure this is in the same folder
    $descriptorspec = [
        0 => ["pipe", "r"], // stdin
        1 => ["pipe", "w"], // stdout
        2 => ["pipe", "w"]  // stderr
    ];

    $process = proc_open($cmd, $descriptorspec, $pipes);

    if (is_resource($process)) {
        fwrite($pipes[0], $input);
        fclose($pipes[0]);

        $output = stream_get_contents($pipes[1]);
        fclose($pipes[1]);

        $errors = stream_get_contents($pipes[2]);
        fclose($pipes[2]);

        $return_value = proc_close($process);

        if ($return_value === 0) {
            $lines = explode("\n", trim($output));
            $path = [];
            foreach ($lines as $line) {
                list($r, $c) = explode(" ", trim($line));
                $path[] = [(int)$r, (int)$c];
            }
            echo json_encode(["path" => $path]);
        } else {
            echo json_encode(["error" => $errors]);
        }
    } else {
        echo json_encode(["error" => "Failed to open process"]);
    }
}
?>
