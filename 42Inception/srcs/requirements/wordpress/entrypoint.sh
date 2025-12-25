#!/bin/bash
set -e

# Replace env vars in wp-config.php
envsubst < /var/www/html/wp-config.php > /var/www/html/wp-config-real.php
mv /var/www/html/wp-config-real.php /var/www/html/wp-config.php

exec "$@"