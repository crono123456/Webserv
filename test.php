#!/usr/bin/php-cgi
<?php

// Always output headers first (CGI style)
header("Content-Type: application/json");

// Method
$method = $_SERVER['REQUEST_METHOD'] ?? 'UNKNOWN';

// Query string (GET params)
$queryString = $_SERVER['QUERY_STRING'] ?? '';
parse_str($queryString, $query);

// Path info (e.g. /uploads/cat.png)
$pathInfo = $_SERVER['PATH_INFO'] ?? '';

// Raw body (POST / PUT)
$rawBody = file_get_contents("php://input");

// Output everything for debugging
$response = [
    "method" => $method,
    "path_info" => $pathInfo,
    "query_string" => $queryString,
    "query_params" => $query,
    "content_type" => $_SERVER['CONTENT_TYPE'] ?? null,
    "content_length" => $_SERVER['CONTENT_LENGTH'] ?? null,
    "raw_body_size" => strlen($rawBody),
];

// Handle methods
if ($method === "POST" || $method === "PUT") {
    file_put_contents("/tmp/upload.bin", $rawBody);
    $response["saved_to"] = "/tmp/upload.bin";
}
else if ($method === "DELETE") {
    $file = "/tmp/upload.bin";
    if (file_exists($file)) {
        unlink($file);
        $response["deleted"] = $file;
    } else {
        $response["deleted"] = "nothing to delete";
    }
}

echo json_encode($response, JSON_PRETTY_PRINT);
