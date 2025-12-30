<script lang="ts" setup>
import { nextTick, reactive, ref, watch } from "vue";
import { ElMessage } from "element-plus";
import type { Recordable } from "@vben/types";
import { Search } from '@vben/icons';

const filterText = ref("");
const visibleDept = ref(false);
const deptList = ref<any[]>([]);
const showDeptName = ref("");
const expandedKeys = ref<any[]>([]);
const treeRef = ref();
// Made reactive and string type to match checkbox true-label
const treeDataFrom = reactive({
  useFlag: '1'
});

const props = defineProps({
  modelValue: String,
  deptName: String,
  query: Boolean,
  placeholder: String,
  readonly: {
    type: Boolean,
    default: false
  },
  leafCheck: {
    type: Boolean,
    default: false
  },
  checkbox: {
    type: Boolean,
    default: false
  },
  checkStrictly: {
    type: Boolean,
    default: false
  }
});

watch(() => filterText.value, (val) => {
    treeRef.value?.filter(val);
  }
);

watch(() => props.deptName, (val) => {
    showDeptName.value = val as string;
  }, { immediate: true }
);

const deptDialog = () => {
  if (props.readonly) return;
  expandedKeys.value = [];
  visibleDept.value = true;
  getDeptList(props.modelValue);
};

const filterNode = (value: string, data: Recordable<any>) => {
  if (!value) return true;
  return data.name.indexOf(value) !== -1;
};

const getDeptList = async (id?: string) => {
  // TODO: Replace with actual API call
  // Mock data for demonstration
  deptList.value = [
    {
      id: '1',
      name: '总公司',
      deptCodeName: '总公司',
      children: [
        { id: '1-1', name: '研发部', deptCodeName: '研发部' },
        { id: '1-2', name: '市场部', deptCodeName: '市场部' }
      ]
    }
  ];
};

const cancelHandle = () => {
  visibleDept.value = false;
  deptList.value = [];
  filterText.value = "";
};

const emit = defineEmits(["update:modelValue", "update:deptName"]);

const clearHandle = () => {
  emit("update:modelValue", "");
  emit("update:deptName", "");
  showDeptName.value = "";
  visibleDept.value = false;
  deptList.value = [];
  filterText.value = "";
};

const commitHandle = () => {
  const node = treeRef.value?.getCurrentNode();
  if (!node) {
    ElMessage.error('请选择部门');
    return;
  }
  emit("update:modelValue", node.id);
  emit("update:deptName", node.name);
  showDeptName.value = node.name;
  visibleDept.value = false;
  deptList.value = [];
  filterText.value = "";
};
</script>

<template>
  <div>
    <el-input v-model="showDeptName" :placeholder="placeholder" @focus="deptDialog" :disabled="readonly">
      <template #append>
        <el-button :icon="Search" @click="deptDialog"></el-button>
      </template>
    </el-input>
    <!-- Fixed: visible.sync is deprecated in Vue 3, used v-model instead -->
    <el-dialog v-model="visibleDept" width="600px" top="20px" :modal="false" :title="placeholder" :close-on-click-modal="false" :close-on-press-escape="false" draggable>
      <!-- Fixed: size="mini" is removed in Element Plus, changed to "small" -->
      <el-form size="small" :inline="true">
        <el-form-item label="关键字">
          <el-input v-model="filterText"></el-input>
        </el-form-item>
        <el-form-item>
          <el-button type="default" @click="getDeptList()">查询</el-button>
          <el-button type="primary" @click="commitHandle()" size="small">确定</el-button>
          <el-button v-if="query" type="info" @click="clearHandle()" size="small">取消</el-button>
        </el-form-item>
        <el-form-item>
          <el-checkbox @change="getDeptList" v-model="treeDataFrom.useFlag" true-label="1" false-label="0">只显示使用中</el-checkbox>
        </el-form-item>
      </el-form>
      <el-tree
        class="filter-tree"
        :data="deptList"
        :check-strictly="checkStrictly"
        :show-checkbox="checkbox"
        :default-expanded-keys="expandedKeys"
        :props="{ label: 'deptCodeName', children: 'children' }"
        :filter-node-method="filterNode"
        :highlight-current="true"
        node-key="id"
        style="height: 450px; overflow-y: auto;"
        ref="treeRef">
      </el-tree>
    </el-dialog>
  </div>
</template>
