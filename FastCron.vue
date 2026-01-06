<template>
  <div class="crontab">
    <el-button class="language" type="primary" link style="margin-top: 4px" @click="switchLang">{{ i18n }}</el-button>
    <el-scrollbar height="260px">
      <el-tabs type="border-card">
        <el-tab-pane>
          <template #label>
            <span>
              {{ text.Seconds.name }}
            </span>
          </template>
          <div class="tabBody">
            <el-row>
              <el-radio v-model="second.cronEvery" value="1">{{ text.Seconds.every }}</el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="second.cronEvery" value="2"
                >{{ text.Seconds.interval[0] }}
                <el-input-number v-model="second.incrementIncrement" size="small" :min="1" :max="60"></el-input-number>
                {{ text.Seconds.interval[1] || "" }}
                <el-input-number v-model="second.incrementStart" size="small" :min="0" :max="59"></el-input-number>
                {{ text.Seconds.interval[2] || "" }}
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="second.cronEvery" class="long" value="3"
                >{{ text.Seconds.specific }}
                <el-select v-model="second.specificSpecific" size="small" multiple>
                  <el-option v-for="val in 60" :key="val" :value="val - 1">{{ val - 1 }}</el-option>
                </el-select>
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="second.cronEvery" value="4"
                >{{ text.Seconds.cycle[0] }}
                <el-input-number v-model="second.rangeStart" size="small" :min="1" :max="60"></el-input-number>
                {{ text.Seconds.cycle[1] || "" }}
                <el-input-number v-model="second.rangeEnd" size="small" :min="0" :max="59"></el-input-number>
                {{ text.Seconds.cycle[2] || "" }}
              </el-radio>
            </el-row>
          </div>
        </el-tab-pane>
        <el-tab-pane>
          <template #label>
            <span>
              {{ text.Minutes.name }}
            </span>
          </template>
          <div class="tabBody">
            <el-row>
              <el-radio v-model="minute.cronEvery" value="1">{{ text.Minutes.every }}</el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="minute.cronEvery" value="2"
                >{{ text.Minutes.interval[0] }}
                <el-input-number v-model="minute.incrementIncrement" size="small" :min="1" :max="60"></el-input-number>
                {{ text.Minutes.interval[1] }}
                <el-input-number v-model="minute.incrementStart" size="small" :min="0" :max="59"></el-input-number>
                {{ text.Minutes.interval[2] || "" }}
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="minute.cronEvery" class="long" value="3"
                >{{ text.Minutes.specific }}
                <el-select v-model="minute.specificSpecific" size="small" multiple>
                  <el-option v-for="val in 60" :key="val" :value="val - 1">{{ val - 1 }}</el-option>
                </el-select>
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="minute.cronEvery" value="4"
                >{{ text.Minutes.cycle[0] }}
                <el-input-number v-model="minute.rangeStart" size="small" :min="1" :max="60"></el-input-number>
                {{ text.Minutes.cycle[1] }}
                <el-input-number v-model="minute.rangeEnd" size="small" :min="0" :max="59"></el-input-number>
                {{ text.Minutes.cycle[2] }}
              </el-radio>
            </el-row>
          </div>
        </el-tab-pane>
        <el-tab-pane>
          <template #label>
            <span>
              {{ text.Hours.name }}
            </span>
          </template>
          <div class="tabBody">
            <el-row>
              <el-radio v-model="hour.cronEvery" value="1">{{ text.Hours.every }}</el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="hour.cronEvery" value="2"
                >{{ text.Hours.interval[0] }}
                <el-input-number v-model="hour.incrementIncrement" size="small" :min="0" :max="23"></el-input-number>
                {{ text.Hours.interval[1] }}
                <el-input-number v-model="hour.incrementStart" size="small" :min="0" :max="23"></el-input-number>
                {{ text.Hours.interval[2] }}
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="hour.cronEvery" class="long" value="3"
                >{{ text.Hours.specific }}
                <el-select v-model="hour.specificSpecific" size="small" multiple>
                  <el-option v-for="val in 24" :key="val" :value="val - 1">{{ val - 1 }}</el-option>
                </el-select>
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="hour.cronEvery" value="4"
                >{{ text.Hours.cycle[0] }}
                <el-input-number v-model="hour.rangeStart" size="small" :min="0" :max="23"></el-input-number>
                {{ text.Hours.cycle[1] }}
                <el-input-number v-model="hour.rangeEnd" size="small" :min="0" :max="23"></el-input-number>
                {{ text.Hours.cycle[2] }}
              </el-radio>
            </el-row>
          </div>
        </el-tab-pane>
        <el-tab-pane>
          <template #label>
            <span>
              {{ text.Day.name }}
            </span>
          </template>
          <div class="tabBody">
            <el-row>
              <el-radio v-model="day.cronEvery" value="1">{{ text.Day.every }}</el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="day.cronEvery" value="2"
                >{{ text.Day.intervalWeek[0] }}
                <el-input-number v-model="week.incrementIncrement" size="small" :min="1" :max="7"></el-input-number>
                {{ text.Day.intervalWeek[1] }}
                <el-select v-model="week.incrementStart" size="small">
                  <el-option v-for="val in 7" :key="val" :label="text.Week[val - 1]" :value="val"></el-option>
                </el-select>
                {{ text.Day.intervalWeek[2] }}
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="day.cronEvery" label="3"
                >{{ text.Day.intervalDay[0] }}
                <el-input-number v-model="day.incrementIncrement" size="small" :min="1" :max="31"></el-input-number>
                {{ text.Day.intervalDay[1] }}
                <el-input-number v-model="day.incrementStart" size="small" :min="1" :max="31"></el-input-number>
                {{ text.Day.intervalDay[2] }}
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="day.cronEvery" class="long" label="4"
                >{{ text.Day.specificWeek }}
                <el-select v-model="week.specificSpecific" size="small" multiple>
                  <el-option v-for="val in 7" :key="val" :label="text.Week[val - 1]" :value="['SUN', 'MON', 'TUE', 'WED', 'THU', 'FRI', 'SAT'][val - 1]"></el-option>
                </el-select>
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="day.cronEvery" class="long" label="5"
                >{{ text.Day.specificDay }}
                <el-select v-model="day.specificSpecific" size="small" multiple>
                  <el-option v-for="val in 31" :key="val" :value="val">{{ val }}</el-option>
                </el-select>
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="day.cronEvery" label="6">{{ text.Day.lastDay }}</el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="day.cronEvery" label="7">{{ text.Day.lastWeekday }}</el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="day.cronEvery" label="8"
                >{{ text.Day.lastWeek[0] }}
                <el-select v-model="day.cronLastSpecificDomDay" size="small">
                  <el-option v-for="val in 7" :key="val" :label="text.Week[val - 1]" :value="val"></el-option>
                </el-select>
                {{ text.Day.lastWeek[1] || "" }}
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="day.cronEvery" label="9">
                <el-input-number v-model="day.cronDaysBeforeEomMinus" size="small" :min="1" :max="31"></el-input-number>
                {{ text.Day.beforeEndMonth[0] }}
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="day.cronEvery" label="10"
                >{{ text.Day.nearestWeekday[0] }}
                <el-input-number v-model="day.cronDaysNearestWeekday" size="small" :min="1" :max="31"></el-input-number>
                {{ text.Day.nearestWeekday[1] }}
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="day.cronEvery" label="11"
                >{{ text.Day.someWeekday[0] }}
                <el-input-number v-model="week.cronNthDayNth" size="small" :min="1" :max="5"></el-input-number>
                <el-select v-model="week.cronNthDayDay" size="small">
                  <el-option v-for="val in 7" :key="val" :label="text.Week[val - 1]" :value="val"></el-option>
                </el-select>
                {{ text.Day.someWeekday[1] }}
              </el-radio>
            </el-row>
          </div>
        </el-tab-pane>
        <el-tab-pane>
          <template #label>
            <span>
              {{ text.Month.name }}
            </span>
          </template>
          <div class="tabBody">
            <el-row>
              <el-radio v-model="month.cronEvery" label="1">{{ text.Month.every }}</el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="month.cronEvery" label="2"
                >{{ text.Month.interval[0] }}
                <el-input-number v-model="month.incrementIncrement" size="small" :min="0" :max="12"></el-input-number>
                {{ text.Month.interval[1] }}
                <el-input-number v-model="month.incrementStart" size="small" :min="0" :max="12"></el-input-number>
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="month.cronEvery" class="long" label="3"
                >{{ text.Month.specific }}
                <el-select v-model="month.specificSpecific" size="small" multiple>
                  <el-option v-for="val in 12" :key="val" :label="val" :value="val"></el-option>
                </el-select>
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="month.cronEvery" label="4"
                >{{ text.Month.cycle[0] }}
                <el-input-number v-model="month.rangeStart" size="small" :min="1" :max="12"></el-input-number>
                {{ text.Month.cycle[1] }}
                <el-input-number v-model="month.rangeEnd" size="small" :min="1" :max="12"></el-input-number>
              </el-radio>
            </el-row>
          </div>
        </el-tab-pane>
        <el-tab-pane>
          <template #label>
            <span> {{ text.Year.name }} </span>
          </template>
          <div class="tabBody">
            <el-row>
              <el-radio v-model="year.cronEvery" label="1">{{ text.Year.every }}</el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="year.cronEvery" label="2"
                >{{ text.Year.interval[0] }}
                <el-input-number v-model="year.incrementIncrement" size="small" :min="1" :max="99"></el-input-number>
                {{ text.Year.interval[1] }}
                <el-input-number v-model="year.incrementStart" size="small" :min="2018" :max="2118"></el-input-number>
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="year.cronEvery" class="long" label="3"
                >{{ text.Year.specific }}
                <el-select v-model="year.specificSpecific" size="small" filterable multiple>
                  <el-option v-for="val in 100" :key="val" :label="2017 + val" :value="2017 + val"></el-option>
                </el-select>
              </el-radio>
            </el-row>
            <el-row>
              <el-radio v-model="year.cronEvery" label="4"
                >{{ text.Year.cycle[0] }}
                <el-input-number v-model="year.rangeStart" size="small" :min="2018" :max="2118"></el-input-number>
                {{ text.Year.cycle[1] }}
                <el-input-number v-model="year.rangeEnd" size="small" :min="2018" :max="2118"></el-input-number>
              </el-radio>
            </el-row>
          </div>
        </el-tab-pane>
      </el-tabs>
    </el-scrollbar>
    <div class="bottom">
      <p class="value">{{ cron }}</p>
      <el-button size="default" @click="close">{{ text.Close }}</el-button>
      <el-button type="primary" size="default" @click="submit">{{ text.Save }}</el-button>
    </div>
  </div>
</template>

<script setup lang="ts">
import { ref, reactive, computed, watch } from "vue";
import Language from "./language/index";

// Props
const props = defineProps<{
  data?: any;
  lang?: string;
}>();

// Emits
const emit = defineEmits<{
  submit: [cron: string];
  close: [];
}>();

// Reactive State
const i18n = ref(props.lang);

const second = reactive({
  cronEvery: "",
  incrementStart: 3,
  incrementIncrement: 5,
  rangeStart: "",
  rangeEnd: "",
  specificSpecific: [] as number[]
});

const minute = reactive({
  cronEvery: "",
  incrementStart: 3,
  incrementIncrement: 5,
  rangeStart: "",
  rangeEnd: "",
  specificSpecific: [] as number[]
});

const hour = reactive({
  cronEvery: "",
  incrementStart: 3,
  incrementIncrement: 5,
  rangeStart: "",
  rangeEnd: "",
  specificSpecific: [] as number[]
});

const day = reactive({
  cronEvery: "",
  incrementStart: 1,
  incrementIncrement: 1,
  rangeStart: "",
  rangeEnd: "",
  specificSpecific: [] as number[],
  cronLastSpecificDomDay: 1,
  cronDaysBeforeEomMinus: "",
  cronDaysNearestWeekday: ""
});

const week = reactive({
  cronEvery: "",
  incrementStart: 1,
  incrementIncrement: 1,
  specificSpecific: [] as string[],
  cronNthDayDay: 1,
  cronNthDayNth: 1
});

const month = reactive({
  cronEvery: "",
  incrementStart: 3,
  incrementIncrement: 5,
  rangeStart: "",
  rangeEnd: "",
  specificSpecific: [] as number[]
});

const year = reactive({
  cronEvery: "",
  incrementStart: 2017,
  incrementIncrement: 1,
  rangeStart: "",
  rangeEnd: "",
  specificSpecific: [] as number[]
});

// Computed
const text = computed(() => {
  return (Language as any)[i18n.value || "zh-CN"];
});

const secondsText = computed(() => {
  let seconds = "";
  const cronEvery = second.cronEvery;
  switch (cronEvery.toString()) {
    case "1":
      seconds = "*";
      break;
    case "2":
      seconds = second.incrementStart + "/" + second.incrementIncrement;
      break;
    case "3":
      second.specificSpecific.forEach((val) => {
        seconds += val + ",";
      });
      seconds = seconds.slice(0, -1);
      break;
    case "4":
      seconds = second.rangeStart + "-" + second.rangeEnd;
      break;
  }
  return seconds;
});

const minutesText = computed(() => {
  let minutes = "";
  const cronEvery = minute.cronEvery;
  switch (cronEvery.toString()) {
    case "1":
      minutes = "*";
      break;
    case "2":
      minutes = minute.incrementStart + "/" + minute.incrementIncrement;
      break;
    case "3":
      minute.specificSpecific.forEach((val) => {
        minutes += val + ",";
      });
      minutes = minutes.slice(0, -1);
      break;
    case "4":
      minutes = minute.rangeStart + "-" + minute.rangeEnd;
      break;
  }
  return minutes;
});

const hoursText = computed(() => {
  let hours = "";
  const cronEvery = hour.cronEvery;
  switch (cronEvery.toString()) {
    case "1":
      hours = "*";
      break;
    case "2":
      hours = hour.incrementStart + "/" + hour.incrementIncrement;
      break;
    case "3":
      hour.specificSpecific.forEach((val) => {
        hours += val + ",";
      });
      hours = hours.slice(0, -1);
      break;
    case "4":
      hours = hour.rangeStart + "-" + hour.rangeEnd;
      break;
  }
  return hours;
});

const daysText = computed(() => {
  let days = "";
  const cronEvery = day.cronEvery;
  switch (cronEvery.toString()) {
    case "1":
      break;
    case "2":
    case "4":
    case "11":
      days = "?";
      break;
    case "3":
      days = day.incrementStart + "/" + day.incrementIncrement;
      break;
    case "5":
      day.specificSpecific.forEach((val) => {
        days += val + ",";
      });
      days = days.slice(0, -1);
      break;
    case "6":
      days = "L";
      break;
    case "7":
      days = "LW";
      break;
    case "8":
      days = day.cronLastSpecificDomDay + "L";
      break;
    case "9":
      days = "L-" + day.cronDaysBeforeEomMinus;
      break;
    case "10":
      days = day.cronDaysNearestWeekday + "W";
      break;
  }
  return days;
});

const weeksText = computed(() => {
  let weeks = "";
  const cronEvery = day.cronEvery;
  switch (cronEvery.toString()) {
    case "1":
    case "3":
    case "5":
      weeks = "?";
      break;
    case "2":
      weeks = week.incrementStart + "/" + week.incrementIncrement;
      break;
    case "4":
      week.specificSpecific.forEach((val) => {
        weeks += val + ",";
      });
      weeks = weeks.slice(0, -1);
      break;
    case "6":
    case "7":
    case "8":
    case "9":
    case "10":
      weeks = "?";
      break;
    case "11":
      weeks = week.cronNthDayDay + "#" + week.cronNthDayNth;
      break;
  }
  return weeks;
});

const monthsText = computed(() => {
  let months = "";
  const cronEvery = month.cronEvery;
  switch (cronEvery.toString()) {
    case "1":
      months = "*";
      break;
    case "2":
      months = month.incrementStart + "/" + month.incrementIncrement;
      break;
    case "3":
      month.specificSpecific.forEach((val) => {
        months += val + ",";
      });
      months = months.slice(0, -1);
      break;
    case "4":
      months = month.rangeStart + "-" + month.rangeEnd;
      break;
  }
  return months;
});

const yearsText = computed(() => {
  let years = "";
  const cronEvery = year.cronEvery;
  switch (cronEvery.toString()) {
    case "1":
      years = "*";
      break;
    case "2":
      years = year.incrementStart + "/" + year.incrementIncrement;
      break;
    case "3":
      year.specificSpecific.forEach((val) => {
        years += val + ",";
      });
      years = years.slice(0, -1);
      break;
    case "4":
      years = year.rangeStart + "-" + year.rangeEnd;
      break;
  }
  return years;
});

const cron = computed(() => {
  return `${secondsText.value || "*"} ${minutesText.value || "*"} ${hoursText.value || "*"} ${daysText.value || "*"} ${monthsText.value || "*"} ${weeksText.value || "?"} ${yearsText.value || "*"}`;
});

// Watch
watch(
  () => props.data,
  () => {
    reset();
  }
);

watch(
  () => props.lang,
  (val) => {
    i18n.value = val;
  }
);

// Methods
const reset = () => {
  // Reset second
  second.cronEvery = "";
  second.incrementStart = 3;
  second.incrementIncrement = 5;
  second.rangeStart = "";
  second.rangeEnd = "";
  second.specificSpecific = [];

  // Reset minute
  minute.cronEvery = "";
  minute.incrementStart = 3;
  minute.incrementIncrement = 5;
  minute.rangeStart = "";
  minute.rangeEnd = "";
  minute.specificSpecific = [];

  // Reset hour
  hour.cronEvery = "";
  hour.incrementStart = 3;
  hour.incrementIncrement = 5;
  hour.rangeStart = "";
  hour.rangeEnd = "";
  hour.specificSpecific = [];

  // Reset day
  day.cronEvery = "";
  day.incrementStart = 1;
  day.incrementIncrement = 1;
  day.rangeStart = "";
  day.rangeEnd = "";
  day.specificSpecific = [];
  day.cronLastSpecificDomDay = 1;
  day.cronDaysBeforeEomMinus = "";
  day.cronDaysNearestWeekday = "";

  // Reset week
  week.cronEvery = "";
  week.incrementStart = 1;
  week.incrementIncrement = 1;
  week.specificSpecific = [];
  week.cronNthDayDay = 1;
  week.cronNthDayNth = 1;

  // Reset month
  month.cronEvery = "";
  month.incrementStart = 3;
  month.incrementIncrement = 5;
  month.rangeStart = "";
  month.rangeEnd = "";
  month.specificSpecific = [];

  // Reset year
  year.cronEvery = "";
  year.incrementStart = 2017;
  year.incrementIncrement = 1;
  year.rangeStart = "";
  year.rangeEnd = "";
  year.specificSpecific = [];
};

const getValue = () => {
  return cron.value;
};

const submit = () => {
  emit("submit", cron.value);
  close();
};

const close = () => {
  emit("close");
};

const switchLang = () => {
  i18n.value = i18n.value === "en-US" ? "zh-CN" : "en-US";
};

// Expose methods for parent component access
defineExpose({
  getValue
});
</script>

<style lang="scss" scoped>
.crontab {
  .language {
    position: absolute;
    right: 25px;
    z-index: 1;
  }
  .el-tabs {
    box-shadow: none;
  }
  .tabBody {
    .el-row {
      margin: 10px 0;
      .long {
        .el-select {
          width: 350px;
        }
      }
      .el-input-number {
        width: 110px;
      }
    }
  }
  .bottom {
    width: 100%;
    text-align: center;
    margin-top: 5px;
    position: relative;
    .value {
      font-size: 18px;
      vertical-align: middle;
    }
  }
}
</style>
